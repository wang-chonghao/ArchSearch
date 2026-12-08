"""Common statistics with explicit resource occupancy semantics."""

from collections import defaultdict
from copy import deepcopy


def normalize_report(result, plan):
    intervals = defaultdict(list)
    for event in result["trace"]:
        for resource in event.get("resources", []):
            if event["end"] > event["start"]:
                intervals[resource].append((event["start"], event["end"]))
    resources = result.setdefault("resources", {})
    for resource in set(resources) | set(intervals):
        spans = sorted(intervals[resource])
        busy, end = 0.0, 0.0
        for begin, stop in spans:
            busy += max(0, stop - max(begin, end))
            end = max(end, stop)
        record = resources.setdefault(resource, {})
        record.setdefault("bytes", 0)
        if result.get("trace_retained") is False:
            busy = record.get("busy_seconds", 0)
        record["busy_seconds"] = busy
        record["utilization"] = busy / result["seconds"] if result["seconds"] else 0
        record["average_bytes_per_second"] = record["bytes"] / result["seconds"] if result["seconds"] else 0
    result.setdefault("bandwidth_models", plan.get("bandwidth_models", {}))
    result.setdefault("bandwidth_allocations", [])
    result.setdefault("transaction_controllers", {})
    result.setdefault("resource_lower_bound_seconds", None)
    result.setdefault("caches", {})
    result["microseconds"] = result["seconds"] * 1e6
    executed = {event["task"] for event in result["trace"]}
    actual_tasks = (
        []
        if result.get("trace_retained") is False
        else [task for task in plan["tasks"] if task["id"] in executed]
    )
    work = defaultdict(float)
    for task in actual_tasks:
        if task["kind"] == "compute" and "work_unit" in task and "work" in task:
            work[task["work_unit"]] += task["work"]
    if result.get("trace_retained") is not False:
        result["work"] = dict(work)
    result["statistics_contract"] = {
        "utilization": "union of modeled resource occupancy intervals / makespan; not fraction of peak bandwidth",
        "average_bytes_per_second": "charged resource bytes / makespan; do not sum bytes across path hops",
        "resource_lower_bound_seconds": "null when backend does not provide a validated bound; not classical roofline",
    }
    # Retain semantic metadata alongside timing; a standalone trace is inspectable.
    keys = (
        "kind",
        "stream",
        "operation",
        "work",
        "work_unit",
        "bytes",
        "mode",
        "route",
        "access",
        "reads",
        "writes",
        "completion_dependencies",
        "submit_after",
        "source_context",
        "dispatch_group",
        "dispatch_unit",
        "dispatch_dependencies",
    )
    result["tasks"] = {
        task["id"]: deepcopy({key: task[key] for key in keys if key in task}) for task in actual_tasks
    }
    return result
