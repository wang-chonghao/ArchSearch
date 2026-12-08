"""Whole-tile dataflow with explicit streams and asynchronous completion waits."""

from dataclasses import dataclass
from types import MappingProxyType
from typing import Mapping

from archsearch.validation import ancestors, fields, name, names, number, require, sequence, unique


@dataclass(frozen=True)
class Data:
    id: str
    size_bytes: int
    initialized: bool


@dataclass(frozen=True)
class Task:
    id: str
    kind: str
    stream: str
    reads: tuple[str, ...]
    writes: tuple[str, ...]
    depends: tuple[str, ...]
    submit_after: str | None
    mode: str | None = None
    operation: str | None = None
    work: float | None = None
    work_unit: str | None = None


@dataclass(frozen=True)
class Workload:
    id: str
    data: Mapping[str, Data]
    tasks: Mapping[str, Task]
    ancestors: Mapping[str, frozenset[str]]

    @classmethod
    def from_dict(cls, raw):
        fields(raw, ("schema", "id", "data", "tasks"), ("description",))
        require(raw["schema"] == "archsearch.workload.v1", "unsupported workload schema")
        data = []
        for item in sequence(raw["data"], "data"):
            fields(item, ("id", "size_bytes", "initialized"))
            require(type(item["initialized"]) is bool, "initialized must be boolean")
            data.append(
                Data(
                    name(item["id"]),
                    number(item["size_bytes"], "data size", integer=True),
                    item["initialized"],
                )
            )
        data = unique(data, "data")
        tasks, previous, blocking = [], {}, {}
        for item in sequence(raw["tasks"], "tasks"):
            require(isinstance(item, dict), "task: expected object")
            common = ("id", "kind", "stream", "depends")
            kind = item.get("kind")
            if kind == "transfer":
                fields(item, (*common, "src", "dst", "mode"))
                require(item["mode"] in ("sync", "async"), "unknown transfer mode")
                reads, writes = (name(item["src"]),), (name(item["dst"]),)
                require(reads != writes, "transfer requires distinct data objects")
            elif kind == "compute":
                fields(item, (*common, "reads", "writes", "operation", "work", "work_unit"))
                reads, writes = names(item["reads"], "reads"), names(item["writes"], "writes")
                name(item["operation"])
                number(item["work"], "work")
                require(item["work_unit"] in ("FLOP", "element_op"), "unsupported work unit")
            elif kind == "wait":
                fields(item, (*common, "for"))
                reads, writes = (), ()
                require(bool(names(item["for"], "wait targets")), "wait requires a completion target")
            else:
                require(False, f"unknown task kind: {kind}")
            task_id, stream = name(item["id"]), name(item["stream"])
            depends = list(names(item["depends"], "dependencies"))
            if stream in blocking:
                depends.append(blocking[stream])
            if kind == "wait":
                depends.extend(item["for"])
            require(set(reads + writes) <= data.keys(), f"{task_id}: unknown data object")
            if kind == "transfer":
                require(
                    data[reads[0]].size_bytes == data[writes[0]].size_bytes,
                    "v1 transfers require equal whole-tile sizes",
                )
            tasks.append(
                Task(
                    task_id,
                    kind,
                    stream,
                    reads,
                    writes,
                    tuple(dict.fromkeys(depends)),
                    previous.get(stream),
                    item.get("mode"),
                    item.get("operation"),
                    item.get("work"),
                    item.get("work_unit"),
                )
            )
            previous[stream] = task_id
            if kind != "transfer" or item["mode"] == "sync":
                blocking[stream] = task_id
        tasks = unique(tasks, "tasks")
        require(bool(tasks), "empty workload")
        # Submission order is distinct from completion order: async copies do
        # not block subsequent independent tasks in the same stream.
        completion = {key: t.depends for key, t in tasks.items()}
        lineage = ancestors(completion)
        ancestors(
            {key: (*t.depends, *((t.submit_after,) if t.submit_after else ())) for key, t in tasks.items()}
        )
        for task in tasks.values():
            for datum in task.reads:
                require(
                    data[datum].initialized or any(datum in tasks[p].writes for p in lineage[task.id]),
                    f"{task.id}: uninitialized read of {datum}; missing producer completion/wait",
                )
        # v1 represents each tile as a separate data object, without implicit
        # aliasing or subranges. Unordered conflicting accesses are errors.
        owners = {}
        for task in tasks.values():
            for datum in set(task.reads + task.writes):
                for other in owners.get(datum, ()):
                    if datum in task.writes or datum in other.writes:
                        require(
                            other.id in lineage[task.id] or task.id in lineage[other.id],
                            f"unordered data hazard on {datum}: {other.id}, {task.id}",
                        )
                owners.setdefault(datum, []).append(task)
        return cls(
            name(raw["id"]), MappingProxyType(data), MappingProxyType(tasks), MappingProxyType(lineage)
        )
