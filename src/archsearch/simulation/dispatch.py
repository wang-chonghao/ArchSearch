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
        self.locked = set()  # Legacy serialized plans only.
        self.capacity_mode = bool(self.spec and self.spec.get("residency") == "capacity")
        self.used = defaultdict(int, self.spec.get("fixed_bytes", {}) if self.spec else {})
        self.peak = dict(self.used)
        self.slots = defaultdict(int)
        self.active = defaultdict(int)
        self.peak_active = defaultdict(int)
        self.blocked = set()
        self.pending = self.groups
        self.dirty = True
        self.remaining = {}
        self.records = []
        self.record_by_group = {}

    def admit(self, now):
        """Oldest ready group first; bypass blocked groups, stable candidate tie-break."""
        if not self.dirty:
            return False
        self.dirty = False
        changed = False
        waiting = []
        for group in self.pending:
            key = group["id"]
            if not self.done.issuperset(group["depends"]):
                waiting.append(group)
                continue
            candidates = group["candidates"]
            if self.capacity_mode and len(candidates) > 1:
                candidates = sorted(candidates, key=self.active.__getitem__)
            blocked_here = key in self.blocked
            for unit in candidates:
                if self.capacity_mode:
                    request = self.spec["requirements"][group["requirements"][unit]]
                    if any(self.slots[g] >= self.spec["limits"][g] for g in request["slots"]):
                        continue
                    if any(self.used[k] + n > self.plan["selected_capacities"][k]
                           for k, n in request["bytes"].items()):
                        self.blocked.add(key)
                        continue
                    for k, n in request["bytes"].items():
                        self.used[k] += n
                        self.peak[k] = max(self.peak.get(k, 0), self.used[k])
                    for g in request["slots"]:
                        self.slots[g] += 1
                    self.active[unit] += 1
                    self.peak_active[unit] = max(self.peak_active[unit], self.active[unit])
                else:
                    locks = set(self.spec["units"][unit]["locks"])
                    if self.locked & locks:
                        continue
                    self.locked.update(locks)
                self.chosen[key] = unit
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
                if self.capacity_mode:
                    record["resident_bytes"] = request["bytes"]
                    record["resident_groups"] = request["slots"]
                    if not blocked_here:
                        self.blocked.discard(key)
                self.records.append(record)
                self.record_by_group[key] = record
                changed = True
                break
            else:
                waiting.append(group)
        self.pending = waiting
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
            self.dirty = True
            unit = self.chosen[group]
            if self.capacity_mode:
                record = self.record_by_group[group]
                for k, n in record["resident_bytes"].items():
                    self.used[k] -= n
                for g in record["resident_groups"]:
                    self.slots[g] -= 1
                self.active[unit] -= 1
            else:
                self.locked.difference_update(self.spec["units"][unit]["locks"])
            self.record_by_group[group]["end"] = now

    def occupancy(self):
        return dict(peak_bytes=self.peak, peak_tasks_by_unit=dict(self.peak_active),
                    capacity_blocked_tasks=len(self.blocked))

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
                **{k: info[k] for k in ("cache_tile_shape", "tensor_shape") if k in info},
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
