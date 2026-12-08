"""Event-driven tile execution with exclusive resource service."""

import heapq
from collections import defaultdict

from archsearch.models.cache import create_cache
from archsearch.validation import require


def simulate(plan, *, retain_trace=True):
    from archsearch.simulation.report import normalize_report

    if "task_templates" in plan:
        # Runtime rows and event state belong to this run, not the reusable plan.
        plan = {**plan, "tasks": []}
    else:
        from archsearch.workload.packed import rows

        plan = {**plan, "tasks": rows(plan["tasks"])}
    result = normalize_report(_simulate(plan, retain_trace=retain_trace), plan)
    # Legacy externally supplied list plans already own all operation records.
    # Honor the summary API there too, after deriving statistics from the trace.
    if not retain_trace:
        result.update(trace=[], tasks={}, bandwidth_allocations=[], trace_retained=False)
    return result


def _simulate(plan, *, retain_trace=True):
    if plan.get("dispatch") or plan.get("bandwidth_models") or "lru" in plan.get("cache_models", {}).values():
        from archsearch.simulation.bandwidth_engine import simulate_bandwidth

        return simulate_bandwidth(plan, retain_trace=retain_trace)

    from archsearch.workload.packed import PackedRows

    if isinstance(plan["tasks"], PackedRows):
        from archsearch.simulation.exclusive import simulate_exclusive

        return simulate_exclusive(plan, retain_trace=retain_trace)

    caches = {
        endpoint: create_cache(policy, plan["selected_capacities"][endpoint])
        for endpoint, policy in plan.get("cache_models", {}).items()
    }
    lru = {endpoint for endpoint, cache in caches.items() if cache.policy == "lru"}
    transfers = {t["id"]: t for t in plan["tasks"] if t["kind"] == "transfer"}
    written = {datum for task in plan["tasks"] for datum in task["writes"]}
    for task in transfers.values():
        if lru.intersection(task["potential_path"]):
            require(
                task["access"] == "read" and task["reads"][0] not in written,
                "LRU currently requires immutable-source read transfers; writeback/coherence unsupported",
            )
    staging = defaultdict(int)
    for task in plan["tasks"]:
        for endpoint in task.get("potential_path", [])[1:-1]:
            if endpoint not in lru:
                staging[endpoint] += task["bytes"]
    for endpoint, size in staging.items():
        require(
            size + plan["reserved_bytes"].get(endpoint, 0) <= plan["selected_capacities"][endpoint],
            f"{endpoint}: conservative full-miss staging exceeds capacity",
        )
    nodes, finish_ids = {}, {}
    traffic = defaultdict(int)
    hit_positions = {}
    for task in plan["tasks"]:
        key = task["id"]
        nodes[key + ":submit"] = {"duration": 0, "resources": [], "depends": [], "task": key}
        prior = key + ":submit"
        stages = []
        if task["kind"] == "compute":
            stages.append((task["exclusive_service_seconds"], [task["execution_resource"]]))
        elif task["kind"] == "transfer":
            for link in task["links"]:
                constraints = [
                    c
                    for c in task["potential_constraints"]
                    if c["resource"] == "link:" + link or link in c.get("links", [])
                ]
                resources, durations = [], []
                for constraint in constraints:
                    bandwidth = constraint["bandwidth"]
                    access = task["access"]
                    rate = bandwidth[access]
                    require(rate > 0, "disabled link direction")
                    if bandwidth["shared"]:
                        rate = min(rate, bandwidth["total"])
                    resource = constraint["resource"] + (":shared" if bandwidth["shared"] else ":" + access)
                    resources.append(resource)
                    durations.append(task["bytes"] / rate)

                stages.append((max(durations) + task["link_latency_seconds"][link], resources))
            # Explicit full-miss staging reserves one whole tile per task.
            # Conservative: no transient reuse or cache replacement is inferred.
        for index, (duration, resources) in enumerate(stages):
            stage = key + ":stage:" + str(index)
            nodes[stage] = {"duration": duration, "resources": resources, "depends": [prior], "task": key}
            prior = stage
        finish_ids[key] = prior
    for task in transfers.values():
        locks = ["cache_lock:" + endpoint for endpoint in task["potential_path"] if endpoint in lru]
        nodes[task["id"] + ":submit"]["resources"] = locks
        nodes[task["id"] + ":submit"]["cache_locks"] = locks
        nodes[finish_ids[task["id"]]]["release_locks"] = locks
    for task in plan["tasks"]:
        entry = nodes[task["id"] + ":submit"]
        entry["depends"] = [finish_ids[d] for d in task["completion_dependencies"]]
        if task["submit_after"]:
            entry["depends"].append(task["submit_after"] + ":submit")
        entry["depends"] = list(dict.fromkeys(entry["depends"]))
    successors, remaining = defaultdict(list), {}
    demand = defaultdict(float)
    for key, node in nodes.items():
        remaining[key] = len(node["depends"])
        for dependency in node["depends"]:
            successors[dependency].append(key)

    rank = {key: index for index, key in enumerate(nodes)}
    ready = {key for key in nodes if not remaining[key]}
    busy, events, trace, completed = set(), [], [], set()
    now, serial = 0.0, 0
    critical = {}
    while ready or events:
        for key in sorted(ready, key=rank.get):
            node = nodes[key]
            if busy.intersection(node["resources"]):
                continue
            if key.endswith(":submit") and node["task"] in transfers:
                task = transfers[node["task"]]
                cut = 0
                for index in range(len(task["potential_path"]) - 2, 0, -1):
                    endpoint = task["potential_path"][index]
                    if endpoint in caches and caches[endpoint].lookup(task["reads"][0]):
                        cut = index
                        break
                hit_positions[task["id"]] = cut
                for index in range(cut):
                    skipped = nodes[task["id"] + ":stage:" + str(index)]
                    skipped["duration"], skipped["resources"] = 0, []
            ready.remove(key)
            for resource in node["resources"]:
                demand[resource] += node["duration"]
            busy.update(node["resources"])
            if ":stage:" in key and node["task"] in transfers:
                for resource in node["resources"]:
                    traffic[resource] += transfers[node["task"]]["bytes"]
            end = now + node["duration"]
            heapq.heappush(events, (end, serial, key))
            serial += 1
            trace.append(
                {"id": key, "task": node["task"], "start": now, "end": end, "resources": node["resources"]}
            )
        require(bool(events), "scheduler deadlock")
        now = events[0][0]
        while events and events[0][0] == now:
            _, _, key = heapq.heappop(events)
            completed.add(key)
            critical[key] = nodes[key]["duration"] + max(
                (critical[parent] for parent in nodes[key]["depends"]), default=0
            )
            if "cache_locks" not in nodes[key]:
                busy.difference_update(nodes[key]["resources"])
            busy.difference_update(nodes[key].get("release_locks", []))
            task_id = nodes[key]["task"]
            if task_id in transfers and key == finish_ids[task_id]:
                task = transfers[task_id]
                for endpoint in task["potential_path"][max(1, hit_positions.get(task_id, 0)) : -1]:
                    if endpoint in caches:
                        caches[endpoint].fill(task["reads"][0], task["bytes"])
            for child in successors[key]:
                remaining[child] -= 1
                if remaining[child] == 0:
                    ready.add(child)
    require(len(completed) == len(nodes), "incomplete task graph")
    bound = max(max(demand.values(), default=0), max(critical.values(), default=0))
    return {
        "schema": "archsearch.simulation.v1",
        "status": "simulated",
        "seconds": now,
        "architecture": plan["architecture"],
        "workload": plan["workload"],
        "resource_lower_bound_seconds": bound,
        "resources": {
            r: {"busy_seconds": d, "utilization": d / now if now else 0, "bytes": traffic[r]}
            for r, d in demand.items()
        },
        "trace": trace,
        "caches": {endpoint: cache.report() for endpoint, cache in caches.items()},
        "reserved_bytes": plan["reserved_bytes"],
        "assumptions": [
            "Exclusive FIFO-ready service; no dynamic bandwidth sharing.",
            "Per-cache full-miss or immutable-object LRU; store-and-forward hops.",
            "Static data reservations; LRU routes lock their caches until transfer completion.",
            "Compute operands are resident; storage bandwidth/latency not charged.",
            "Link latency occupies the resource conservatively.",
            "Resource lower bound is not a calibrated hardware prediction.",
        ],
    }
