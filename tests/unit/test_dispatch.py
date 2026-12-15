import runpy
import json
from copy import deepcopy
from archsearch.simulation.dispatch import materialize
from archsearch.simulation.engine import simulate
import unittest
from pathlib import Path

from archsearch.components.models import Compute, Storage
from archsearch.workload import Program
from archsearch.workload.packed import rows

ROOT = Path(__file__).resolve().parents[2]
EXAMPLE = runpy.run_path(str(ROOT / "workloads/multicu_gemm.py"))


def eager_plan(compact):
    """Reference execution: instantiate every candidate before scheduling."""
    result = deepcopy(compact)
    result["tasks"] = []
    for group in result["dispatch"]["groups"]:
        group["tasks"] = {}
        for unit in group["candidates"]:
            rows = materialize(result, group, unit)
            group["tasks"][unit] = [row["id"] for row in rows]
            result["tasks"].extend(rows)
        del group["templates"]
    del result["task_templates"]
    return result


class DispatchTests(unittest.TestCase):
    def run_case(self, count=2, mode="dynamic", **kwargs):
        architecture, mapping = EXAMPLE["setup"](count, mode, **kwargs)
        compiled = EXAMPLE["make_workload"]().compile(architecture, mapping)
        result = compiled.run()
        self.assertEqual(result, simulate(eager_plan(compiled.plan)))
        return result

    def test_gemm_scaling_and_work_conservation(self):
        times = []
        for count in (1, 2, 4):
            result = self.run_case(count)
            self.assertEqual(result["work"]["FLOP"], 2 * 64 * 32 * 32)
            self.assertEqual(len(result["dispatches"]), 8)
            self.assertEqual(len(result["tasks"]), 72)
            self.assertEqual(result["resources"]["shared_link:dram:memory_bus:shared"]["bytes"], 24576)
            times.append(result["seconds"])
            for unit in {r["unit"] for r in result["dispatches"]}:
                spans = sorted((r["start"], r["end"]) for r in result["dispatches"] if r["unit"] == unit)
                self.assertTrue(all(a[1] <= b[0] for a, b in zip(spans, spans[1:])))
        self.assertGreater(times[0], times[1])
        self.assertGreater(times[1], times[2])

    def test_heterogeneous_dynamic_decides_at_completion(self):
        static = self.run_case(2, "static", slow_first=True)
        dynamic = self.run_case(2, "dynamic", slow_first=True)
        self.assertEqual(sum(r["unit"] == "cu0" for r in static["dispatches"]), 4)
        self.assertLess(sum(r["unit"] == "cu0" for r in dynamic["dispatches"]), 4)
        self.assertLess(dynamic["seconds"], static["seconds"])
        self.assertEqual(dynamic["work"], static["work"])

    def test_static_explicit_placement(self):
        a, m = EXAMPLE["setup"](2, "static")
        m["dispatch"]["tasks"]["output_tiles"]["placement"] = lambda indices, candidates: candidates[1]
        result = EXAMPLE["make_workload"]().compile(a, m).run()
        self.assertTrue(all(r["unit"] == "cu1" for r in result["dispatches"]))

    def test_bypasses_ready_task_waiting_for_busy_resource(self):
        a, m = EXAMPLE["setup"](2)
        p = Program("bypass")
        unit = p.role("tensor", Compute)
        for task, work in [("first", 1000), ("blocked", 100), ("later", 100)]:
            with p.task(task, grid=(1,)):
                p.compute(unit, "matmul.fp16", work=work, work_unit="FLOP")
        m["roles"] = {}
        m["routes"] = {}
        for config in m["dispatch"]["units"].values():
            config["roles"] = {"tensor": config["roles"]["tensor"]}
            config["routes"] = {}
        m["dispatch"]["tasks"] = {
            key: dict(candidates=[cu]) for key, cu in [("first", "cu0"), ("blocked", "cu0"), ("later", "cu1")]
        }
        result = p.compile(a, m).run()
        rows = {r["group"]: r for r in result["dispatches"]}
        self.assertEqual(rows["later[0]"]["start"], 0)
        self.assertGreater(rows["blocked[0]"]["start"], 0)

    def test_explicit_dependency_blocks_dispatch(self):
        a, m = EXAMPLE["setup"](2)
        m["dispatch"]["dependencies"] = {"output_tiles[0,1]": ["output_tiles[0,0]"]}
        result = EXAMPLE["make_workload"]().compile(a, m).run()
        rows = {r["group"]: r for r in result["dispatches"]}
        self.assertGreaterEqual(rows["output_tiles[0,1]"]["start"], rows["output_tiles[0,0]"]["end"])

    def test_invalid_mode_and_cycle(self):
        a, m = EXAMPLE["setup"](2)
        m["dispatch"]["mode"] = "guess"
        with self.assertRaisesRegex(ValueError, "mode"):
            EXAMPLE["make_workload"]().compile(a, m)
        a, m = EXAMPLE["setup"](2)
        m["dispatch"]["dependencies"] = {
            "output_tiles[0,0]": ["output_tiles[0,1]"],
            "output_tiles[0,1]": ["output_tiles[0,0]"],
        }
        with self.assertRaisesRegex(ValueError, "cycle"):
            EXAMPLE["make_workload"]().compile(a, m)

    def test_one_unit_static_dynamic_identical(self):
        static = self.run_case(1, "static")
        dynamic = self.run_case(1, "dynamic")
        self.assertEqual(static["seconds"], dynamic["seconds"])
        self.assertEqual(static["resources"], dynamic["resources"])

    def test_shared_bandwidth_competition_not_per_cu_replays(self):
        shared = self.run_case(4, shared_bus=True)
        independent = self.run_case(4, shared_bus=False)
        self.assertGreater(shared["seconds"], independent["seconds"])
        self.assertTrue(any(len(item["rates"]) > 1 for item in shared["bandwidth_allocations"]))

    def test_later_producer_explicit_dependency(self):
        a, m = EXAMPLE["setup"](2)
        p = Program("producer_consumer")
        mem = p.role("external", Storage, kind="memory")
        buf = p.role("local", Storage, kind="buffer")
        unit = p.role("tensor", Compute)
        load = p.route("load", mem, buf)
        store = p.route("store", buf, mem, access="write")
        global_data = p.tensor("intermediate", (16, 16), "fp32", mem)
        local = p.tensor("local", (16, 16), "fp32", buf)
        with p.task("consumer", grid=(1,)):
            p.copy(global_data, local, route=load)
            p.compute(unit, "matmul.fp16", reads=[local], work=100, work_unit="FLOP")
        with p.task("producer", grid=(1,)):
            p.compute(unit, "matmul.fp16", writes=[local], work=100, work_unit="FLOP")
            p.copy(local, global_data, route=store)
        m["dispatch"]["tasks"] = {"consumer": dict(candidates=["cu1"]), "producer": dict(candidates=["cu0"])}
        m["dispatch"]["dependencies"] = {"consumer[0]": ["producer[0]"]}
        result = p.compile(a, m).run()
        records = result["dispatches"]
        self.assertEqual([r["task"] for r in records], ["producer", "consumer"])
        self.assertGreaterEqual(records[1]["start"], records[0]["end"])
        m["dispatch"].pop("dependencies")
        with self.assertRaisesRegex(ValueError, "uninitialized global"):
            p.compile(a, m)

    def test_overlapping_candidate_resources_are_not_double_booked(self):
        a, m = EXAMPLE["setup"](2)
        m["dispatch"]["units"]["cu1"] = m["dispatch"]["units"]["cu0"]
        result = EXAMPLE["make_workload"]().compile(a, m).run()
        records = result["dispatches"]
        self.assertTrue(all(x["end"] <= y["start"] for x, y in zip(records, records[1:])))

    def test_candidate_capacity_and_route_validation(self):
        a, m = EXAMPLE["setup"](2)
        m["dispatch"]["units"]["cu1"]["routes"]["load"] = ["cu0.load"]
        with self.assertRaisesRegex(ValueError, "endpoints"):
            EXAMPLE["make_workload"]().compile(a, m)

    def test_token_transaction_alternatives_do_not_issue_packets(self):
        from dataclasses import replace

        from archsearch.models.transfer.bandwidth import validate_model

        a, m = EXAMPLE["setup"](2)
        pool = a.bandwidth_ports["dram:memory_bus"]
        model = dict(
            kind="token_bucket",
            units=pool.model["units"],
            mode="transaction",
            burst_bytes=256,
            transaction_bytes=128,
            cache_line_bytes=256,
            max_outstanding=2,
            response_latency_seconds=1e-9,
        )
        validate_model(model, pool.links)
        a = replace(a, bandwidth_ports={pool.id: replace(pool, model=model)})
        compiled = EXAMPLE["make_workload"]().compile(a, m)
        result = compiled.run()
        self.assertEqual(result, simulate(eager_plan(compiled.plan)))
        controller = result["transaction_controllers"]["dram:memory_bus"]
        self.assertEqual(controller["issued"], 24576 // 128)
        self.assertEqual(controller["outstanding"], 0)
        self.assertLessEqual(controller["peak_outstanding"], 2)

    def test_cache_identity_survives_candidate_binding(self):
        result = self.run_case(2, cached=True)
        self.assertGreater(result["caches"]["llc"]["hits"], 0)
        self.assertEqual(result["work"]["FLOP"], 131072)
        resources = result["resources"]
        refill = resources["link:dram_llc:shared"]["bytes"]
        self.assertLess(refill, 16384)
        self.assertEqual(resources["shared_link:dram:memory_bus:shared"]["bytes"], refill + 8192)


class CompactDispatchTests(unittest.TestCase):
    def test_serializable_reusable_templates_and_candidate_independent_limit(self):
        a, m = EXAMPLE["setup"](4)
        p = EXAMPLE["make_workload"]()
        compiled = p.compile(a, m, max_tasks=80)
        plan = json.loads(json.dumps(compiled.plan))
        self.assertEqual(plan["tasks"], [])
        self.assertEqual(len(plan["task_templates"]), 4)
        self.assertEqual(sum(len(rows(t)) for t in plan["task_templates"].values()), 36)
        before = json.dumps(plan, sort_keys=True)
        result = simulate(plan)
        self.assertEqual(result, simulate(eager_plan(plan)))
        self.assertEqual(result, simulate(plan))
        self.assertEqual(json.dumps(plan, sort_keys=True), before)
        self.assertEqual(len(result["tasks"]), 72)

    def test_all_candidates_still_validate_before_execution(self):
        a, m = EXAMPLE["setup"](2)
        m["dispatch"]["units"]["cu1"]["routes"]["load"] = ["cu0.load"]
        with self.assertRaisesRegex(ValueError, "route"):
            EXAMPLE["make_workload"]().compile(a, m)
