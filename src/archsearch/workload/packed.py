"""Lossless, JSON-serializable instruction templates with affine scalar columns.

Rows are reconstructed on access; repeated operation structure is stored once.
Integer induction variables and IDs use exact affine runs, never float fitting.
"""

from array import array
from base64 import b64decode, b64encode
from bisect import bisect_right
from copy import deepcopy
import json
import re
import struct
import sys
import zlib


_ID = re.compile(r"^(.*?)([0-9]+)$")


def _shape(value, scalars):
    if type(value) in (int, float):
        scalars.append(value)
        return ["i" if type(value) is int else "f"]
    if isinstance(value, str):
        match = _ID.match(value)
        if match and str(int(match[2])) == match[2]:
            scalars.append(int(match[2]))
            return ["s", match[1]]
    if isinstance(value, dict):
        return ["d", [[key, _shape(item, scalars)] for key, item in value.items()]]
    if isinstance(value, (list, tuple)):
        return ["t" if isinstance(value, tuple) else "l", [_shape(v, scalars) for v in value]]
    return ["v", value]


def _restore(shape, values):
    kind = shape[0]
    if kind in ("i", "f"):
        return next(values)
    if kind == "s":
        return shape[1] + str(next(values))
    if kind == "d":
        return {key: _restore(node, values) for key, node in shape[1]}
    if kind in ("l", "t"):
        result = [_restore(node, values) for node in shape[1]]
        return tuple(result) if kind == "t" else result
    return shape[1]


class PackedRows(dict):
    """Dictionary wire format plus read-only list-like access to decoded rows.

    append/freeze are compiler-only. Iteration and integer indexing yield fresh
    rows, so runtime edits cannot mutate shared templates. JSON uses dict.items.
    """

    def __init__(self, wire=None):
        super().__init__(wire or {"schema": "archsearch.rows.v1", "count": 0, "patterns": [], "refs": ""})
        self._refs = array("Q")
        self._keys = {}
        self._counts = []
        self._ends = {}
        self._readers = {}
        self._frozen = wire is not None
        if wire is not None:
            raw = zlib.decompress(b64decode(dict.__getitem__(self, "refs")))
            self._refs = array("Q", (v[0] for v in struct.iter_unpack("<Q", raw)))

    def append(self, row):
        if self._frozen:
            raise TypeError("instruction templates are immutable")
        scalars = []
        shape = _shape(row, scalars)
        signature = json.dumps(shape, separators=(",", ":"), ensure_ascii=False)
        pattern = self._keys.get(signature)
        patterns = dict.__getitem__(self, "patterns")
        if pattern is None:
            pattern = len(patterns)
            self._keys[signature] = pattern
            patterns.append({"shape": shape, "columns": [[] for _ in scalars]})
            self._counts.append(0)
        occurrence = self._counts[pattern]
        if pattern >= 2**32 or occurrence >= 2**32:
            raise ValueError("instruction template index exceeds 32-bit range")
        for runs, value in zip(patterns[pattern]["columns"], scalars):
            if runs:
                start, stop, base, step = runs[-1]
                if stop - start == 1 and type(value) is int and type(base) is int:
                    runs[-1][1], runs[-1][3] = stop + 1, value - base
                    continue
                expected = base + (occurrence - start) * step if type(base) is int else base
                if type(value) is type(base) and (
                    value == expected if type(value) is int else value.hex() == base.hex()
                ):
                    runs[-1][1] += 1
                    continue
            runs.append([occurrence, occurrence + 1, value, 0])
        self._counts[pattern] += 1
        self._refs.append((pattern << 32) | occurrence)
        dict.__setitem__(self, "count", len(self._refs))

    def freeze(self):
        if not self._frozen:
            encoded = self._refs
            if sys.byteorder != "little":
                encoded = array("Q", self._refs)
                encoded.byteswap()
            raw = encoded.tobytes()
            dict.__setitem__(self, "refs", b64encode(zlib.compress(raw)).decode("ascii"))
            self._keys.clear()
            self._frozen = True
        return self

    def __len__(self):
        return dict.__getitem__(self, "count")

    def __iter__(self):
        return (self[index] for index in range(len(self)))

    def __getitem__(self, index):
        if isinstance(index, str):
            return dict.__getitem__(self, index)
        if isinstance(index, slice):
            return [self[i] for i in range(*index.indices(len(self)))]
        if index < 0:
            index += len(self)
        if not 0 <= index < len(self):
            raise IndexError(index)
        ref = self._refs[index]
        pattern, occurrence = ref >> 32, ref & 0xFFFFFFFF
        item = dict.__getitem__(self, "patterns")[pattern]
        values = []
        for column, runs in enumerate(item["columns"]):
            key = pattern, column
            ends = self._ends.get(key)
            if ends is None or not self._frozen:
                ends = [run[1] for run in runs]
                if self._frozen:
                    self._ends[key] = ends
            start, _, base, step = runs[bisect_right(ends, occurrence)]
            values.append(base + (occurrence - start) * step if type(base) is int else base)
        return _restore(item["shape"], iter(values))

    def readonly(self, index):
        """Internal read-only view: new root, shared invariant nested attributes.

        Consumers replacing reads/writes/context must assign new containers.
        Public integer indexing continues to return fully independent rows.
        """
        if not self._frozen:
            return self[index]
        ref = self._refs[index]
        pattern, occurrence = ref >> 32, ref & 0xFFFFFFFF
        reader = self._readers.get(pattern)
        if reader is None:
            item = dict.__getitem__(self, "patterns")[pattern]
            columns = iter(item["columns"])

            def build(shape):
                kind = shape[0]
                if kind in ("i", "f", "s"):
                    runs = next(columns)
                    ends = [run[1] for run in runs]

                    def get(at):
                        start, _, base, step = runs[bisect_right(ends, at)]
                        value = base + (at - start) * step if type(base) is int else base
                        return shape[1] + str(value) if kind == "s" else value

                    if len(runs) == 1 and runs[0][3] == 0:
                        return get(0), None
                    return None, get
                if kind == "v":
                    return shape[1], None
                if kind == "d":
                    entries = [(key, *build(node)) for key, node in shape[1]]
                    if all(get is None for _, _, get in entries):
                        return {key: value for key, value, _ in entries}, None
                    return None, lambda at: {
                        key: value if get is None else get(at) for key, value, get in entries
                    }
                entries = [build(node) for node in shape[1]]
                constructor = tuple if kind == "t" else list
                if all(get is None for _, get in entries):
                    return constructor(value for value, _ in entries), None
                return None, lambda at: constructor(
                    value if get is None else get(at) for value, get in entries
                )

            value, get = build(item["shape"])
            reader = get if get is not None else lambda at: value
            self._readers[pattern] = reader
        return dict(reader(occurrence))

    def __deepcopy__(self, memo):
        self.freeze()
        result = PackedRows(deepcopy(dict(self.items()), memo))
        memo[id(self)] = result
        return result


def rows(value):
    if isinstance(value, PackedRows):
        return value
    if isinstance(value, dict) and value.get("schema") == "archsearch.rows.v1":
        return PackedRows(value)
    return value


def read_rows(value):
    value = rows(value)
    if isinstance(value, PackedRows):
        return (value.readonly(i) for i in range(len(value)))
    return iter(value)
