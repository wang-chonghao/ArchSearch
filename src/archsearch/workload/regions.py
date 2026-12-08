"""Exact rectangular region algebra and read/write dependency frontiers."""

from bisect import bisect_left, bisect_right, insort_right


def intersection(a, b):
    box = tuple((max(x, u), min(y, v)) for (x, y), (u, v) in zip(a, b))
    return box if len(a) == len(b) and all(x < y for x, y in box) else None


def subtract(box, cut):
    """Disjoint boxes covering box minus cut, without element enumeration."""
    hit = intersection(box, cut)
    if hit is None:
        return [box]
    core = list(box)
    result = []
    for axis, (low, high) in enumerate(hit):
        start, stop = core[axis]
        if start < low:
            piece = list(core)
            piece[axis] = (start, low)
            result.append(tuple(piece))
        if high < stop:
            piece = list(core)
            piece[axis] = (high, stop)
            result.append(tuple(piece))
        core[axis] = (low, high)
    return result


class BoxMap:
    """Mutable box values; indexed candidate lookup, exact geometry filtering.

    Stable box keys reuse index entries. Deleted fragments are ignored by queries.
    """

    def __init__(self):
        self.values = {}
        self.known = set()
        self.axes = None
        self.widths = []

    def put(self, box, value):
        box = tuple(map(tuple, box))
        if self.axes is None:
            self.axes = [[] for _ in box]
            self.widths = [0] * len(box)
        if box not in self.known:
            self.known.add(box)
            for axis, (start, stop) in enumerate(box):
                insort_right(self.axes[axis], (start, box))
                self.widths[axis] = max(self.widths[axis], stop - start)
        self.values[box] = value

    def overlaps(self, box):
        if not self.values:
            return []
        windows = []
        for axis, (start, stop) in enumerate(box):
            # Compare scalar starts: tuple keys can have arbitrary rank.
            entries = self.axes[axis]
            lo = bisect_right(entries, start - self.widths[axis], key=lambda x: x[0])
            hi = bisect_left(entries, stop, key=lambda x: x[0])
            windows.append((hi - lo, axis, lo, hi))
        _, axis, lo, hi = min(windows)
        return [
            (other, self.values[other])
            for _, other in self.axes[axis][lo:hi]
            if other in self.values and intersection(box, other) is not None
        ]


class RegionFrontier:
    """Disjoint fragments retain latest writer, pending readers and initialization."""

    def __init__(self):
        self.storage = {}

    def _pieces(self, storage, box):
        bucket = self.storage.setdefault(storage, BoxMap())
        box = tuple(map(tuple, box))
        hits = bucket.overlaps(box)
        missing = [box]
        for old, _ in hits:
            missing = [part for piece in missing for part in subtract(piece, old)]
        return bucket, box, hits, missing

    def missing(self, storage, box, initialized=False):
        if initialized:
            return []
        _, _, hits, missing = self._pieces(storage, box)
        return missing + [intersection(tuple(map(tuple, box)), old) for old, state in hits if not state[2]]

    def access(self, storage, box, event, *, write=False, initialized=False, allow_uninitialized=False):
        bucket, box, hits, missing = self._pieces(storage, box)
        if not write and not allow_uninitialized and self.missing(storage, box, initialized):
            raise ValueError(f"{event}: uninitialized read of {storage} region {box}")
        deps = set()
        for old, (writer, readers, valid) in hits:
            if writer is not None:
                deps.add(writer)
            if write:
                deps.update(readers)
            del bucket.values[old]
            for rest in subtract(old, box):
                bucket.put(rest, (writer, readers, valid))
            hit = intersection(old, box)
            bucket.put(
                hit,
                (event, frozenset(), True) if write else (writer, readers | {event}, valid or initialized),
            )
        for piece in missing:
            bucket.put(
                piece, (event, frozenset(), True) if write else (None, frozenset([event]), initialized)
            )
        deps.discard(event)
        return deps


class RegionIndex:
    """Compatibility checker for clients requiring exact or disjoint boxes."""

    def __init__(self):
        self.tensors = {}

    def add(self, tensor, bounds):
        box = tuple(map(tuple, bounds))
        bucket = self.tensors.setdefault(tensor, BoxMap())
        if box in bucket.values:
            return
        if bucket.overlaps(box):
            raise ValueError(f"{tensor}: partially overlapping regions are unsupported")
        bucket.put(box, True)
