"""Workload execution front end using a selected architecture instance."""

from archsearch.dsl.model import Workload
from archsearch.mapping import build_plan


class Simulator:
    """Shared simulator implementation. Supports explicit tile planning and event timing."""

    def __init__(self, instance):
        self.instance = instance

    def plan(self, workload, mapping):
        from archsearch.workload import Program

        if isinstance(workload, Program):
            return workload.compile(self.instance.architecture, mapping).plan
        return build_plan(self.instance.architecture, Workload.from_dict(workload), mapping)

    def run(self, workload, mapping, *, timeline=None, retain_trace=True):
        from archsearch.simulation.engine import simulate

        from archsearch.validation import require
        require(timeline is None or retain_trace, "timeline requires retained trace")
        result = simulate(self.plan(workload, mapping), retain_trace=retain_trace)
        if timeline is not None:
            from archsearch.simulation.timeline import write_timeline

            write_timeline(result, timeline)
        return result
