"""Measure compact compilation and execution; no hardware calibration implied."""

import argparse
import gc
import json
from pathlib import Path
import statistics
import sys
import time
import tracemalloc

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "src"), str(ROOT)]
from tests.unit.test_dispatch import EXAMPLE, eager_plan
from tests.unit.test_event_expansion import run_mode
from archsearch.simulation.bandwidth_engine import simulate_bandwidth
from archsearch.simulation.report import normalize_report


def measure(action, repeats=3):
    samples = []
    for _ in range(repeats):
        gc.collect()
        start = time.perf_counter()
        result = action()
        samples.append(time.perf_counter() - start)
        del result
    gc.collect()
    tracemalloc.start()
    result = action()
    _, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    return result, dict(median_seconds=statistics.median(samples), peak_python_bytes=peak)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--k", type=int, default=2048)
    parser.add_argument("--repeats", type=int, default=3)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    a, m = EXAMPLE["setup"](2)
    m["parameters"] = {"M": 32, "N": 32, "K": args.k}
    p = EXAMPLE["make_workload"]()
    c, compilation = measure(lambda: p.compile(a, m, max_tasks=1000000), args.repeats)

    def summary():
        runtime = {**c.plan, "tasks": []}
        result = simulate_bandwidth(runtime, retain_trace=False, diagnostics=True)
        return normalize_report(result, runtime)

    eager, old = measure(lambda: run_mode(c.plan, "eager", False), args.repeats)
    full, new = measure(lambda: run_mode(c.plan), args.repeats)
    brief, compact = measure(summary, args.repeats)
    assert eager[0] == full[0]
    assert full[0]["seconds"] == brief["seconds"] and full[0]["work"] == brief["work"]
    old["event_storage"] = eager[1]
    new["event_storage"] = full[1]
    compact["event_storage"] = brief.pop("event_storage")
    result = dict(
        shape=[32, 32, args.k],
        cus=2,
        compilation=compilation,
        compact_plan_bytes=len(json.dumps(c.plan)),
        full_candidate_plan_bytes=len(json.dumps(eager_plan(c.plan))),
        eager_full_trace=old,
        compact_full_trace=new,
        compact_summary=compact,
        predicted_seconds=brief["seconds"],
        full_reports_equal=True,
        notes="Runtime medians measured without tracemalloc; Python allocation peaks measured separately. Eager is current reference backend, not historical compiler.",
    )
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(result, indent=2), encoding="utf-8")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
