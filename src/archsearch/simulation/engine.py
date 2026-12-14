"""Single event engine: exclusive compute and bandwidth-limited transfer service."""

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
    from archsearch.simulation.bandwidth_engine import simulate_bandwidth

    return simulate_bandwidth(plan, retain_trace=retain_trace)
