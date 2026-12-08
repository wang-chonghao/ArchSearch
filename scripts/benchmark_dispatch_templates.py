"""Compare compact dispatch with the eager reference used by regression tests."""

import sys, json, time, tracemalloc, gc
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "src"), str(ROOT)]
from tests.unit.test_dispatch import EXAMPLE, eager_plan
from archsearch.simulation.engine import simulate

a, m = EXAMPLE["setup"](4)
m["parameters"] = {"M": 128, "N": 128, "K": 64}
t = time.perf_counter()
c = EXAMPLE["make_workload"]().compile(a, m)
compile_s = time.perf_counter() - t
compact = c.plan
eager = eager_plan(compact)
summary = {
    "shape": [128, 128, 64],
    "cus": 4,
    "compile_seconds": compile_s,
    "templates": len(compact["task_templates"]),
    "template_operations": sum(map(len, compact["task_templates"].values())),
    "eager_operations": len(eager["tasks"]),
    "compact_json_bytes": len(json.dumps(compact).encode()),
    "eager_json_bytes": len(json.dumps(eager).encode()),
}
results = {}
for name, plan in [("compact", compact), ("eager", eager)]:
    gc.collect()
    tracemalloc.start()
    t = time.perf_counter()
    result = simulate(plan)
    elapsed = time.perf_counter() - t
    _, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    results[name] = result
    summary[name] = {
        "runtime_seconds_with_tracemalloc": elapsed,
        "peak_runtime_bytes": peak,
        "predicted_seconds": result["seconds"],
    }
    print(name, summary[name], flush=True)
assert results["compact"] == results["eager"]
output = ROOT / "outputs/dispatch-template-benchmark.json"
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(json.dumps(summary, indent=2))
print(json.dumps(summary, indent=2))
