"""Reproduce eager versus dependency-ready event storage on a long reduction."""

import gc
import json
from pathlib import Path
import sys
import time
import tracemalloc

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "src"), str(ROOT)]
from tests.unit.test_dispatch import EXAMPLE
from tests.unit.test_event_expansion import run_mode


def main():
    architecture, mapping = EXAMPLE["setup"](2)
    mapping["parameters"] = {"M": 32, "N": 32, "K": 2048}
    plan = EXAMPLE["make_workload"]().compile(architecture, mapping).plan
    measurements, reports = {}, {}
    for mode, reclaim in (("eager", False), ("ready", True)):
        gc.collect()
        tracemalloc.start()
        start = time.perf_counter()
        result, stats = run_mode(plan, mode, reclaim)
        elapsed = time.perf_counter() - start
        _, peak = tracemalloc.get_traced_memory()
        tracemalloc.stop()
        measurements[mode] = dict(runtime_seconds=elapsed, peak_bytes=peak, event_storage=stats)
        reports[mode] = result
    assert reports["eager"] == reports["ready"]
    document = dict(
        shape=[32, 32, 2048],
        cus=2,
        measurements=measurements,
        predicted_seconds=reports["ready"]["seconds"],
        full_reports_equal=True,
    )
    output = ROOT / "outputs/event-expansion-benchmark.json"
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(document, indent=2), encoding="utf-8")
    print(json.dumps(document, indent=2))


if __name__ == "__main__":
    main()
