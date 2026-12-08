"""Linear-space validation for DSL-generated, forward-ordered operations.

The DSL inserts direct RAW/WAR/WAW frontier edges. Verify those edges explicitly
instead of constructing every node's transitive ancestor set. Raw JSON workloads
continue to use the general unordered graph validator.
"""

from collections.abc import Mapping
from types import MappingProxyType

from archsearch.dsl.model import Data, Task, Workload
from archsearch.validation import name, number, require
from .packed import PackedRows, read_rows
from .regions import RegionFrontier


class TaskTable(Mapping):
    def __init__(self, records):
        self.records = records.freeze()

    def __len__(self):
        return len(self.records)

    def __iter__(self):
        return (f"t{i}" for i in range(len(self)))

    def __getitem__(self, key):
        if not isinstance(key, str) or not key.startswith("t") or not key[1:].isdigit():
            raise KeyError(key)
        index = int(key[1:])
        if key != f"t{index}" or index >= len(self):
            raise KeyError(key)
        row = self.records.readonly(index)
        for field in ("reads", "writes", "depends"):
            row[field] = tuple(row[field])
        return Task(**row)


def ordered_workload(raw, *, regions=None):
    hazards = RegionFrontier()
    data = {
        d["id"]: Data(name(d["id"]), number(d["size_bytes"], "data size", integer=True), d["initialized"])
        for d in raw["data"]
    }
    records = PackedRows()
    previous, blocking, writers, readers = {}, {}, {}, {}
    for index, row in enumerate(read_rows(raw["tasks"])):
        key, kind, stream = row["id"], row["kind"], row["stream"]
        require(key == f"t{index}", "structured task IDs must be forward ordered")
        if kind == "transfer":
            reads, writes = (row["src"],), (row["dst"],)
            require(reads != writes, "transfer requires distinct data objects")
            require(data[reads[0]].size_bytes == data[writes[0]].size_bytes, "transfer size mismatch")
        else:
            reads, writes = tuple(row.get("reads", [])), tuple(row.get("writes", []))
        deps = list(row["depends"])
        if stream in blocking:
            deps.append(blocking[stream])
        if kind == "wait":
            require(bool(row["for"]), "wait requires completion targets")
            deps.extend(row["for"])
        deps = tuple(dict.fromkeys(deps))
        require(
            all(d.startswith("t") and d[1:].isdigit() and 0 <= int(d[1:]) < index for d in deps),
            "structured dependency must refer to an earlier operation",
        )
        if regions is not None:
            frontier = set()
            for write, refs in ((False, reads), (True, writes)):
                for datum in refs:
                    info = regions[datum]
                    frontier.update(
                        hazards.access(
                            info["tensor"],
                            info["bounds"],
                            key,
                            write=write,
                            initialized=data[datum].initialized,
                        )
                    )
            require(frontier <= set(deps), f"{key}: missing direct region hazard dependency")
        else:
            frontier = set()
            for datum in reads:
                require(data[datum].initialized or datum in writers, f"{key}: uninitialized read of {datum}")
                if datum in writers:
                    frontier.add(writers[datum])
            for datum in writes:
                if datum in writers:
                    frontier.add(writers[datum])
                frontier.update(readers.get(datum, ()))
            require(frontier <= set(deps), f"{key}: missing direct data hazard dependency")
            for datum in reads:
                readers.setdefault(datum, set()).add(key)
            for datum in writes:
                writers[datum] = key
                readers.pop(datum, None)
        task = Task(
            key,
            kind,
            stream,
            reads,
            writes,
            deps,
            previous.get(stream),
            row.get("mode"),
            row.get("operation"),
            row.get("work"),
            row.get("work_unit"),
        )
        records.append(vars(task))
        previous[stream] = key
        if kind != "transfer" or row["mode"] == "sync":
            blocking[stream] = key
    require(len(records) > 0, "empty workload")
    return Workload(name(raw["id"]), MappingProxyType(data), TaskTable(records), MappingProxyType({}))
