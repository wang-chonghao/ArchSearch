"""Compact direct-dependency index; only ready operations become event nodes."""

from array import array

from archsearch.validation import require
from archsearch.workload.packed import PackedRows, read_rows


class OperationFrontier:
    def __init__(self, source, activate, inspect):
        self.source, self.activate = source, activate
        count = len(source)
        require(count < 2**31, "operation frontier exceeds index range")
        self.pending = array("I", [0]) * count
        self.waits = bytearray(count)
        self.offsets = array("Q", [0]) * (2 * count + 1)
        edges = array("Q")
        for index, row in enumerate(read_rows(source)):
            inspect(row)
            self.waits[index] = row["kind"] == "wait"
            events = set()
            for dependency in row["completion_dependencies"]:
                parent = self.index(dependency)
                require(parent < index, "compact operations must be forward ordered")
                events.add(2 * parent + (0 if self.waits[parent] else 1))
            if row["submit_after"]:
                parent = self.index(row["submit_after"])
                require(parent < index, "compact submission order must be forward ordered")
                events.add(2 * parent)
            self.pending[index] = len(events)
            for event in events:
                edges.append((event << 32) | index)
                self.offsets[event + 1] += 1
        for i in range(1, len(self.offsets)):
            self.offsets[i] += self.offsets[i - 1]
        cursor = array("Q", self.offsets)
        self.successors = array("I", [0]) * len(edges)
        for edge in edges:
            event, child = edge >> 32, edge & 0xFFFFFFFF
            self.successors[cursor[event]] = child
            cursor[event] += 1
        self.remaining = count

    def row(self, index):
        return self.source.readonly(index) if isinstance(self.source, PackedRows) else self.source[index]

    @staticmethod
    def index(identifier):
        return int(identifier.rsplit("t", 1)[1])

    def start(self):
        for index, pending in enumerate(self.pending):
            if not pending:
                self.activate(self, index, True)

    def signal(self, task_id, *, submitted, completed):
        index = self.index(task_id)
        events = [2 * index] if submitted else []
        if completed and not self.waits[index]:
            events.append(2 * index + 1)
        for event in events:
            for at in range(self.offsets[event], self.offsets[event + 1]):
                child = self.successors[at]
                self.pending[child] -= 1
                if not self.pending[child]:
                    self.activate(self, child, False)
        if completed:
            self.remaining -= 1
