"""Event-boundary fluid bandwidth allocation; no cycle polling."""

from collections import defaultdict
from math import inf

from archsearch.models.cache.runtime import CacheRuntime
from archsearch.models.transfer.bandwidth import TokenBucket, fair_rates
from archsearch.models.transfer.transactions import TransactionController
from archsearch.validation import require


def simulate_bandwidth(plan, *, event_mode="ready", reclaim=True, diagnostics=False, retain_trace=True):
    from archsearch.simulation.dispatch import Dispatcher, BoundRows
    from archsearch.simulation.frontier import OperationFrontier
    from archsearch.workload.packed import PackedRows

    from archsearch.simulation.event_expansion import build_task_events, completion_key, validate_transfer

    require(event_mode in ("ready", "eager"), "event_mode must be ready or eager")
    dispatcher = Dispatcher(plan)
    cache_runtime = CacheRuntime(plan)
    specs = plan.get("bandwidth_models", {})
    enabled, buckets, controllers = {}, {}, {}
    for pool, spec in specs.items():
        model, bw = spec["model"], spec["bandwidth"]
        available = set(model["units"].values())
        selected = spec["active_units"]
        if selected is not None:
            require(
                isinstance(selected, list) and selected and len(set(selected)) == len(selected),
                "active_units must be a nonempty unique list",
            )
        enabled[pool] = set(selected) if selected is not None else available
        require(enabled[pool] <= available, "unknown active unit")
        if model.get("mode") == "transaction":
            controllers[pool] = TransactionController(model, bw)
        elif model["kind"] == "token_bucket":
            for direction in ("read", "write", "total"):
                rate = bw.get(direction)
                if rate:
                    burst = model["burst_bytes"]
                    buckets[pool, direction] = TokenBucket(
                        rate, burst, model.get("initial_tokens_bytes", burst)
                    )
    nodes, finish, by_task = {}, {}, {}
    staging = defaultdict(int)
    task_nodes = defaultdict(list)
    ready, pending, children = [], {}, defaultdict(list)
    root_priority = {}

    event_order = {}
    created_count = completed_count = peak_nodes = 0
    deferred = set()
    frontiers, task_frontiers = {}, {}
    resource_live, resource_since, busy_seconds = defaultdict(int), {}, defaultdict(float)
    executed_work = defaultdict(float)

    def install(batch, *, internal=False):
        nonlocal created_count, peak_nodes
        nodes.update(batch)
        created_count += len(batch)
        peak_nodes = max(peak_nodes, len(nodes))
        for key, node in batch.items():
            task_nodes[node["task"]].append(node)
            pending[key] = len(node["deps"])
            for parent in node["deps"]:
                children[parent].append(key)
                if internal:
                    # A newly expanded body precedes later operations that also
                    # wait on this submit. Match the original eager graph order.
                    children[parent].sort(key=lambda child: event_order[child])
            if not pending[key]:
                ready.append(key)

    def expand(task):
        batch = build_task_events(task, specs, controllers)
        batch.pop(task["id"] + ":submit")
        order = event_order[task["id"] + ":submit"]
        for index, key in enumerate(batch, 1):
            event_order[key] = (*order[:-1], index)
        install(batch, internal=True)
        deferred.remove(task["id"])

    def inspect_task(task):
        validate_transfer(task, specs, enabled, controllers)
        for endpoint in task.get("potential_path", [])[1:-1]:
            if plan.get("cache_models", {}).get(endpoint) != "lru":
                staging[endpoint] += task["bytes"]

    def activate(frontier, index, root):
        task = frontier.row(index)
        task_id = task["id"]
        by_task[task_id] = task
        task_frontiers[task_id] = frontier
        finish[task_id] = completion_key(task, specs, controllers)
        key = task_id + ":submit"
        event_order[key] = (group_order.get(task.get("dispatch_group"), 0), index, 0)
        if root and "dispatch_group" in task:
            root_priority[key] = (0, *event_order[key])
        deferred.add(task_id)
        install({key: {"task": task_id, "deps": [], "duration": 0}})
        if "task_templates" in plan and retain_trace:
            plan["tasks"].append(task)

    def add_tasks(tasks):
        if event_mode == "ready" and isinstance(tasks, (PackedRows, BoundRows)):
            frontier = OperationFrontier(tasks, activate, inspect_task)
            frontiers[id(frontier)] = frontier
            frontier.start()
            ready.sort(key=lambda key: root_priority.get(key, (1, 0, 0, 0)))
            return
        batch = {}
        for index, task in enumerate(tasks):
            task_id = task["id"]
            by_task[task_id] = task
            validate_transfer(task, specs, enabled, controllers)
            for endpoint in task.get("potential_path", [])[1:-1]:
                if plan.get("cache_models", {}).get(endpoint) != "lru":
                    staging[endpoint] += task["bytes"]
            finish[task_id] = completion_key(task, specs, controllers)
            if event_mode == "eager":
                events = build_task_events(task, specs, controllers)
            else:
                events = {task_id + ":submit": {"task": task_id, "deps": [], "duration": 0}}
                deferred.add(task_id)
            group_rank = group_order.get(task.get("dispatch_group"), 0)
            for ordinal, key in enumerate(events):
                event_order[key] = (group_rank, index, ordinal)
            batch.update(events)
        for task in tasks:
            deps = [finish[d] for d in task["completion_dependencies"]]
            if task["submit_after"]:
                deps.append(task["submit_after"] + ":submit")
            key = task["id"] + ":submit"
            batch[key]["deps"] = list(dict.fromkeys(deps))
            if not deps and "dispatch_group" in task:
                root_priority[key] = (0, *event_order[key])
        install(batch)
        ready.sort(key=lambda key: root_priority.get(key, (1, 0, 0, 0)))

    group_order = {g["id"]: i for i, g in enumerate(dispatcher.groups)}
    add_tasks(plan["tasks"])

    def load_tasks(tasks):
        if event_mode != "ready":
            plan["tasks"].extend(tasks)
        add_tasks(tasks)

    dispatcher.load_tasks = load_tasks
    if plan.get("dispatch"):
        from archsearch.simulation.dispatch import staging_reservations

        staging = staging_reservations(plan)
    for endpoint, size in staging.items():
        require(
            size + plan["reserved_bytes"].get(endpoint, 0) <= plan["selected_capacities"][endpoint],
            "full-miss staging exceeds capacity",
        )
    active, fixed, busy, trace = {}, {}, set(), {}
    now, allocations = 0.0, []
    traffic = defaultdict(int)

    def cache_events(parent, transfers, reason):
        """Splice real cache traffic into the triggering operation's dependency chain."""
        if not transfers:
            return
        task_id = nodes[parent]["task"]
        prior = parent
        batch = {}
        for index, transfer in enumerate(transfers):
            extra = dict(transfer, kind="transfer", id=f"{task_id}:{reason}:{index}")
            validate_transfer(extra, specs, enabled, controllers)
            events = build_task_events(extra, specs, controllers)
            submit = extra["id"] + ":submit"
            events.pop(submit)
            for key, event in events.items():
                event["task"] = task_id
                event["cache_action"] = reason
                event["deps"] = [prior if dep == submit else dep for dep in event["deps"]]
                if "gate" in event:
                    event["transfer"] = extra
                event_order[key] = (*event_order[parent][:-1], len(batch)+1)
                batch[key] = event
            prior = completion_key(extra, specs, controllers)
        # Async submission may unblock another stream immediately. Only the actual
        # transfer must wait for a fetch. Writebacks delay completion dependents.
        for child in list(children[parent]):
            if reason == "writeback" or nodes[child]["task"] == task_id:
                children[parent].remove(child)
                children[prior].append(child)
        if reason == "writeback":
            finish[task_id] = prior
        install(batch)

    def finish_node(key, discard=False):
        nonlocal completed_count
        completed_count += 1
        task_id = nodes[key]["task"]
        if not discard:
            if key == finish[task_id]:
                if nodes[key].get("cache_action") != "writeback":
                    cache_events(key, cache_runtime.complete(by_task[task_id]), "writeback")
                if key == finish[task_id]:
                    cache_runtime.release(task_id)
                    dispatcher.complete(by_task[task_id], now)
            if "release" in nodes[key]:
                controllers[nodes[key]["release"]].complete()
            trace[key]["end"] = now
            for resource in set(trace[key]["resources"]):
                resource_live[resource] -= 1
                if resource_live[resource] == 0:
                    busy_seconds[resource] += now - resource_since.pop(resource)
            if not retain_trace:
                trace.pop(key)
            busy.discard(nodes[key].get("compute"))
        for child in children.pop(key, []):
            pending[child] -= 1
            if not pending[child]:
                ready.append(child)
        frontier = task_frontiers.get(task_id)
        if frontier is not None:
            completed_task = key == finish[task_id]
            frontier.signal(task_id, submitted=key == task_id + ":submit", completed=completed_task)
            if completed_task:
                task_frontiers.pop(task_id)
                if not frontier.remaining:
                    frontiers.pop(id(frontier))
        if reclaim:
            if key == finish[task_id]:
                task_nodes.pop(task_id, None)
                by_task.pop(task_id, None)
                finish.pop(task_id, None)
            nodes.pop(key)
            pending.pop(key, None)
            root_priority.pop(key, None)
            event_order.pop(key, None)

    while completed_count < created_count or len(dispatcher.done) < len(dispatcher.groups):
        # Drain zero-duration submission/admission events before dividing bandwidth.
        changed = True
        while changed:
            changed = dispatcher.admit(now)
            ordered = [
                key
                for key in ready
                if "controller" not in nodes[key]
                or dispatcher.state(by_task[nodes[key]["task"]]) == "discard"
            ]
            for pool, controller in controllers.items():
                waiting = [
                    key
                    for key in ready
                    if nodes[key].get("controller") == pool
                    and dispatcher.state(by_task[nodes[key]["task"]]) == "active"
                ]
                ordered.extend(controller.ordered(waiting, nodes))
            for key in ordered:
                node = nodes[key]
                state = dispatcher.state(by_task[node["task"]])
                if state == "waiting":
                    continue
                if state == "discard":
                    if node["task"] in deferred:
                        expand(by_task[node["task"]])
                    ready.remove(key)
                    finish_node(key, discard=True)
                    changed = True
                    continue
                if node.get("compute") in busy:
                    continue
                if "controller" in node:
                    controller = controllers[node["controller"]]
                    if controller.deadline(now, node["packet"], node["access"]) > now:
                        continue
                    controller.admit(now, node["packet"], node["access"], node["unit"])
                if key == node["task"] + ":submit":
                    if cache_runtime.blocked(by_task[node["task"]]):
                        continue
                    if node["task"] in deferred:
                        expand(by_task[node["task"]])
                    task = by_task[node["task"]]
                    if task["kind"] == "compute" and "work_unit" in task and "work" in task:
                        executed_work[task["work_unit"]] += task["work"]
                    cut = cache_runtime.begin(task)
                    if cut:
                        for candidate in task_nodes[node["task"]]:
                            hop = candidate.get("hop")
                            if hop is not None and (hop < cut if task["access"] == "read" else hop >= cut):
                                for field in ("bytes", "controller", "gate", "release"):
                                    candidate.pop(field, None)
                                candidate["duration"] = 0
                                candidate["cache_skipped"] = True
                    if cache_runtime.before:
                        reason = "read_fill" if task["access"] == "read" else "fetch_on_write"
                        cache_events(key, cache_runtime.before, reason)
                ready.remove(key)
                trace[key] = {
                    "id": key,
                    "task": node["task"],
                    "start": now,
                    "end": None,
                    "cache_skipped": node.get("cache_skipped", False),
                    **({"cache_action": node["cache_action"]} if "cache_action" in node else {}),
                }
                trace[key]["resources"] = []
                if node.get("compute"):
                    trace[key]["resources"] = [node["compute"]]
                if "bytes" in node:
                    trace[key]["resources"] = [
                        c["resource"] + (":shared" if c["bandwidth"]["shared"] else ":" + node["access"])
                        for c in node["constraints"]
                        if not (
                            c["resource"].startswith("shared_link:")
                            and specs.get(c["resource"].removeprefix("shared_link:"), {})
                            .get("model", {})
                            .get("kind")
                            == "token_bucket"
                        )
                    ]
                    for resource in set(trace[key]["resources"]):
                        if resource_live[resource] == 0:
                            resource_since[resource] = now
                        resource_live[resource] += 1
                    active[key] = float(node["bytes"])
                    for constraint in node["constraints"]:
                        suffix = ":shared" if constraint["bandwidth"]["shared"] else ":" + node["access"]
                        traffic[constraint["resource"] + suffix] += node["bytes"]
                else:
                    for resource in set(trace[key]["resources"]):
                        if resource_live[resource] == 0:
                            resource_since[resource] = now
                        resource_live[resource] += 1
                    duration = node["duration"]
                    if "gate" in node:
                        task = node.get("transfer", by_task[node["task"]])
                        admission = now
                        for pool in node["gate"]:
                            if specs[pool]["model"]["kind"] == "token_bucket":
                                for direction in (task["access"], "total"):
                                    if (pool, direction) in buckets:
                                        admission = max(
                                            admission, buckets[pool, direction].reserve(now, task["bytes"])
                                        )
                        duration = admission - now
                    if node.get("compute"):
                        busy.add(node["compute"])
                    if duration == 0:
                        finish_node(key)
                        changed = True
                    else:
                        fixed[key] = now + duration
        if completed_count == created_count and len(dispatcher.done) == len(dispatcher.groups):
            break
        rates = {key: float("inf") for key in active}
        constraints = defaultdict(dict)
        for key in active:
            for constraint in nodes[key]["constraints"]:
                resource = constraint["resource"]
                pool = resource.removeprefix("shared_link:")
                spec = specs.get(pool)
                if spec and spec["model"]["kind"] == "token_bucket":
                    continue
                bw = constraint["bandwidth"]
                access = nodes[key]["access"]
                constraints[resource, access][key] = (bw[access], spec)
                if bw["shared"]:
                    constraints[resource, "total"][key] = (bw["total"], spec)
        for (_, direction), members in constraints.items():
            rate, spec = next(iter(members.values()))
            if spec:
                units = {key: spec["model"]["units"][nodes[key]["link"]] for key in members}
                pool = next(p for p, value in specs.items() if value is spec)
                shares = fair_rates(rate, units, enabled[pool] if spec["model"]["kind"] == "static" else None)
            else:
                shares = {key: rate / len(members) for key in members}
            for key, share in shares.items():
                rates[key] = min(rates[key], share)
        deadlines = {key: now + amount / rates[key] for key, amount in active.items()}
        deadlines.update(fixed)
        wakes = [
            controllers[nodes[key]["controller"]].deadline(now, nodes[key]["packet"], nodes[key]["access"])
            for key in ready
            if "controller" in nodes[key] and dispatcher.state(by_task[nodes[key]["task"]]) == "active"
        ]
        next_time = min([*deadlines.values(), *wakes], default=inf)
        require(next_time < inf, "bandwidth scheduler deadlock")
        if active and retain_trace:
            allocations.append({"start": now, "end": next_time, "rates": dict(rates)})
        elapsed = next_time - now
        for key in active:
            active[key] = max(0, active[key] - elapsed * rates[key])
        now = next_time
        for key, deadline in deadlines.items():
            if deadline == now:
                active.pop(key, None)
                fixed.pop(key, None)
                finish_node(key)
    result = {
        "schema": "archsearch.simulation.v1",
        "status": "simulated",
        "architecture": plan["architecture"],
        "workload": plan["workload"],
        "seconds": now,
        "trace": list(trace.values()),
        "dispatches": dispatcher.report(),
        **({"residency": dispatcher.occupancy()} if dispatcher.capacity_mode else {}),
        "bandwidth_allocations": allocations,
        "bandwidth_models": specs,
        "transaction_controllers": {
            pool: {
                "issued": c.issued,
                "charged_bytes": c.issued * c.model["transaction_bytes"],
                "peak_outstanding": c.peak,
                "outstanding": c.outstanding,
                "tokens": dict(c.tokens),
            }
            for pool, c in controllers.items()
        },
        "reserved_bytes": plan["reserved_bytes"],
        "caches": cache_runtime.report(),
        "resources": {resource: {"bytes": size} for resource, size in traffic.items()},
        "assumptions": [
            "Event-driven fluid service, fair by downstream unit then request.",
            "Static shares include idle enabled units; unused shares are not redistributed.",
            "Token mode is explicit: tile approximation or round-robin transaction admission.",
            "Transaction objects are line-aligned; full-line charges; byte offsets are not modeled.",
            "Tokens meter shared ingress; links model separate physical service; slots release after response latency.",
            "Per-cache write policies; dirty evictions block completion. Resident dirty tiles are not flushed at exit.",
        ],
    }

    if not retain_trace:
        result["trace_retained"] = False
        result["work"] = dict(executed_work)
        for resource, seconds in busy_seconds.items():
            result["resources"].setdefault(resource, {"bytes": 0})["busy_seconds"] = seconds
    if diagnostics:
        result["event_storage"] = dict(
            mode=event_mode,
            reclaim=reclaim,
            created=created_count,
            completed=completed_count,
            peak_live_nodes=peak_nodes,
            final_live_nodes=len(nodes),
            deferred_operations=len(deferred),
            unfinished_frontiers=len(frontiers),
        )
    return result
