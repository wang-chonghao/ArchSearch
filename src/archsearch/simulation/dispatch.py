"""Task-level nonpreemptive admission, independent of event cost models."""

from collections import defaultdict
from copy import deepcopy

from archsearch.validation import require
from archsearch.workload.packed import PackedRows, rows as unpack_rows


def staging_reservations(plan):
    """Conservative capacity per candidate unit, never sum mutually exclusive replicas."""
    if "dispatch_staging" in plan:
        return plan["dispatch_staging"]
    requests = defaultdict(lambda: defaultdict(lambda: defaultdict(int)))
    for task in plan["tasks"]:
        if task["kind"] != "transfer":
            continue
        for endpoint in task["potential_path"][1:-1]:
            if plan.get("cache_models", {}).get(endpoint) != "lru":
                requests[endpoint][task["dispatch_unit"]][task["dispatch_group"]] += task["bytes"]
    return {
        endpoint: sum(max(groups.values()) for groups in units.values())
        for endpoint, units in requests.items()
    }


class Dispatcher:
    def __init__(self, plan):
        self.plan = (
            {
                **plan,
                "task_templates": {key: unpack_rows(value) for key, value in plan["task_templates"].items()},
            }
            if "task_templates" in plan
            else plan
        )
        self.load_tasks = None
        self.spec = plan.get("dispatch")
        self.groups = self.spec["groups"] if self.spec else []
        self.chosen = {}
        self.done = set()
        self.locked = set()
        self.remaining = {}
        self.records = []
        self.record_by_group = {}

    def admit(self, now):
        """Oldest ready group first; bypass blocked groups, stable candidate tie-break."""
        changed = False
        for group in self.groups:
            key = group["id"]
            if key in self.chosen or not set(group["depends"]) <= self.done:
                continue
            for unit in group["candidates"]:
                locks = set(self.spec["units"][unit]["locks"])
                if self.locked & locks:
                    continue
                self.chosen[key] = unit
                self.locked.update(locks)
                if "templates" in group:
                    tasks = materialize(self.plan, group, unit)
                    self.load_tasks(tasks)
                    self.remaining[key] = len(tasks)
                else:
                    self.remaining[key] = set(group["tasks"][unit])
                record = dict(
                    group=key,
                    unit=unit,
                    start=now,
                    end=None,
                    task=group["task"],
                    indices=group["indices"],
                    mode=self.spec["mode"],
                )
                self.records.append(record)
                self.record_by_group[key] = record
                changed = True
                break
        return changed

    def state(self, task):
        if not self.spec:
            return "active"
        selected = self.chosen.get(task["dispatch_group"])
        if selected is None:
            return "waiting"
        return "active" if selected == task["dispatch_unit"] else "discard"

    def complete(self, task, now):
        if not self.spec:
            return
        group = task["dispatch_group"]
        if isinstance(self.remaining[group], int):
            self.remaining[group] -= 1
        else:
            self.remaining[group].remove(task["id"])
        if not self.remaining[group]:
            self.done.add(group)
            self.locked.difference_update(self.spec["units"][self.chosen[group]]["locks"])
            self.record_by_group[group]["end"] = now

    def report(self):
        if self.spec:
            require(len(self.done) == len(self.groups), "incomplete dispatch groups")
        return self.records


class BoundRows:
    """A chosen CU binding over shared instructions; no per-tile DAG copy."""

    def __init__(self, plan, group, unit):
        self.template = unpack_rows(plan["task_templates"][group["templates"][unit]])
        self.group, self.unit = group, unit
        self.prefix = f"g{group['ordinal']}.{unit}."
        global_ids = group["global_ids"]
        if global_ids.get("schema") == "archsearch.rows.v1":
            self.global_ids = {row["local"]: row["global"] for row in unpack_rows(global_ids)}
        else:
            self.global_ids = global_ids[unit]

        self.regions = {}
        for info in unpack_rows(group.get("region_views", [])):
            local = info["local"]
            identity = self.global_ids.get(local, self.prefix + local)
            self.regions[identity] = dict(
                tensor=(info["tensor"] if local in self.global_ids else self.prefix + info["tensor"]),
                bounds=info["bounds"],
            )

    def __len__(self):
        return len(self.template)

    def __iter__(self):
        return (self[i] for i in range(len(self)))

    def __getitem__(self, index):
        row = (
            self.template.readonly(index)
            if isinstance(self.template, PackedRows)
            else deepcopy(self.template[index])
        )
        row["id"] = self.prefix + row["id"]
        row["completion_dependencies"] = [self.prefix + d for d in row["completion_dependencies"]]
        if row["submit_after"]:
            row["submit_after"] = self.prefix + row["submit_after"]
        row["stream"] = self.prefix + row["stream"]
        for field in ("reads", "writes"):
            row[field] = [self.global_ids.get(d, self.prefix + d) for d in row[field]]
        if self.regions:
            row["regions"] = {d: self.regions[d] for d in set(row["reads"] + row["writes"])}
        row.update(
            dispatch_group=self.group["id"],
            dispatch_unit=self.unit,
            dispatch_dependencies=self.group["depends"],
        )
        row["source_context"] = [
            dict(kind="task", name=self.group["task"], indices=self.group["indices"]),
            *row["source_context"],
        ]
        return row


def materialize(plan, group, unit):
    return BoundRows(plan, group, unit)
