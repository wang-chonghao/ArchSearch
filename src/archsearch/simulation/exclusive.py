"""Streaming implementation of the legacy exclusive-resource timing model.

Preserves submit/stage IDs, event ordering, link-latency occupancy and lower bounds.
Only ready operations are instantiated; dependencies live in a compact index.
"""

from array import array
from collections import defaultdict
import heapq

from archsearch.models.cache import create_cache
from archsearch.validation import require
from .frontier import OperationFrontier


def simulate_exclusive(plan, *, retain_trace=True):
    source = plan["tasks"]
    caches = {
        endpoint: create_cache(policy, plan["selected_capacities"][endpoint])
        for endpoint, policy in plan.get("cache_models", {}).items()
    }
    require(all(cache.policy != "lru" for cache in caches.values()), "LRU uses the bandwidth backend")
    staging, traffic, demand, work = (
        defaultdict(int),
        defaultdict(int),
        defaultdict(float),
        defaultdict(float),
    )
    nodes, tasks, finishes = {}, {}, {}
    ready, busy, events, trace = set(), set(), [], []
    submitted_cp = array("d", [0.0]) * len(source)
    completed_cp = array("d", [0.0]) * len(source)
    now, serial, max_critical = 0.0, 0, 0.0

    def inspect(task):
        for endpoint in task.get("potential_path", [])[1:-1]:
            staging[endpoint] += task["bytes"]

    def activate(frontier, index, root):
        task = frontier.row(index)
        tasks[task["id"]] = task
        cp = max((completed_cp[frontier.index(d)] for d in task["completion_dependencies"]), default=0.0)
        if task["submit_after"]:
            cp = max(cp, submitted_cp[frontier.index(task["submit_after"])])
        key = task["id"] + ":submit"
        nodes[key] = dict(task=task["id"], index=index, stage=-1, duration=0, resources=[], critical=cp)
        ready.add(key)

    frontier = OperationFrontier(source, activate, inspect)
    for endpoint, size in staging.items():
        require(
            size + plan["reserved_bytes"].get(endpoint, 0) <= plan["selected_capacities"][endpoint],
            f"{endpoint}: conservative full-miss staging exceeds capacity",
        )
    frontier.start()

    def build_stages(task, index):
        stages = []
        if task["kind"] == "compute":
            stages.append((task["exclusive_service_seconds"], [task["execution_resource"]]))
            work[task["work_unit"]] += task["work"]
        elif task["kind"] == "transfer":
            cut = 0
            for position in range(len(task["potential_path"]) - 2, 0, -1):
                endpoint = task["potential_path"][position]
                if endpoint in caches and caches[endpoint].lookup(task["reads"][0]):
                    cut = position
                    break
            task["_cache_cut"] = cut
            for position, link in enumerate(task["links"]):
                resources, durations = [], []
                for constraint in task["potential_constraints"]:
                    if constraint["resource"] != "link:" + link and link not in constraint.get("links", []):
                        continue
                    bw, access = constraint["bandwidth"], task["access"]
                    rate = min(bw[access], bw["total"]) if bw["shared"] else bw[access]
                    require(rate > 0, "disabled link direction")
                    resources.append(constraint["resource"] + (":shared" if bw["shared"] else ":" + access))
                    durations.append(task["bytes"] / rate)
                stages.append(
                    (0, [])
                    if position < cut
                    else (max(durations) + task["link_latency_seconds"][link], resources)
                )
        prior = task["id"] + ":submit"
        for stage, (duration, resources) in enumerate(stages):
            key = task["id"] + ":stage:" + str(stage)
            nodes[key] = dict(
                task=task["id"],
                index=index,
                stage=stage,
                duration=duration,
                resources=resources,
                critical=0.0,
            )
            nodes[prior]["next"] = key
            prior = key
        finishes[task["id"]] = prior

    while ready or events:
        for key in sorted(ready, key=lambda k: (nodes[k]["index"], nodes[k]["stage"])):
            node = nodes[key]
            if busy.intersection(node["resources"]):
                continue
            task = tasks[node["task"]]
            if node["stage"] == -1:
                build_stages(task, node["index"])
            ready.remove(key)
            for resource in node["resources"]:
                demand[resource] += node["duration"]
                if task["kind"] == "transfer":
                    traffic[resource] += task["bytes"]
            busy.update(node["resources"])
            end = now + node["duration"]
            heapq.heappush(events, (end, serial, key))
            serial += 1
            if retain_trace:
                trace.append(dict(id=key, task=node["task"], start=now, end=end, resources=node["resources"]))
        require(bool(events), "scheduler deadlock")
        now = events[0][0]
        while events and events[0][0] == now:
            _, _, key = heapq.heappop(events)
            node = nodes.pop(key)
            task_id, index = node["task"], node["index"]
            cp = node["critical"] + node["duration"]
            max_critical = max(max_critical, cp)
            busy.difference_update(node["resources"])
            if node["stage"] == -1:
                submitted_cp[index] = cp
            done = key == finishes[task_id]
            if done:
                completed_cp[index] = cp
                task = tasks.pop(task_id)
                if task["kind"] == "transfer":
                    for endpoint in task["potential_path"][max(1, task.get("_cache_cut", 0)) : -1]:
                        if endpoint in caches:
                            caches[endpoint].fill(task["reads"][0], task["bytes"])
                finishes.pop(task_id)
            if "next" in node:
                nodes[node["next"]]["critical"] = cp
                ready.add(node["next"])
            frontier.signal(task_id, submitted=node["stage"] == -1, completed=done)
    require(frontier.remaining == 0, "incomplete task graph")
    result = {
        "schema": "archsearch.simulation.v1",
        "status": "simulated",
        "seconds": now,
        "architecture": plan["architecture"],
        "workload": plan["workload"],
        "resource_lower_bound_seconds": max(max(demand.values(), default=0), max_critical),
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
    if not retain_trace:
        result.update(trace_retained=False, work=dict(work))
    return result
