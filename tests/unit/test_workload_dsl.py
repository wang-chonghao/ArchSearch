import runpy
import unittest
from pathlib import Path

from archsearch.components.models import Compute, Register, Storage
from archsearch.workload import Program
from archsearch.workload.ir import Block

ROOT = Path(__file__).resolve().parents[2]
EXAMPLE = runpy.run_path(str(ROOT / "workloads/tiled_gemm.py"))


class WorkloadDslTests(unittest.TestCase):
    def example(self):
        return (EXAMPLE["make_workload"](), EXAMPLE["make_architecture"](), EXAMPLE["make_mapping"]())

    def test_gemm_work_capacity_and_reused_input_tiles(self):
        p, a, m = self.example()
        compiled = p.compile(a, m)
        result = compiled.run()
        self.assertEqual(result["work"]["FLOP"], 2 * 32**3)
        self.assertEqual(compiled.plan["reserved_bytes"]["scratch"], 2048)
        self.assertEqual(len(compiled.workload["tasks"]), 36)
        # A and B each contain four distinct tiles, reused by output tiles.
        self.assertEqual(len(compiled.workload["data"]), 15)
        self.assertGreater(result["seconds"], 2 * 32**3 / 2e12)

    def test_ir_remains_structured_and_limits_expansion(self):
        p, a, m = self.example()
        self.assertIsInstance(p.body[0], Block)
        self.assertEqual(len(p.body[0].body[0].body), 4)
        with self.assertRaisesRegex(ValueError, "limit"):
            p.compile(a, m, max_tasks=5)
        self.assertEqual(len(p.body), 1)

    def test_slot_overwrite_waits_for_previous_reader(self):
        p, a, m = self.example()
        compiled = p.compile(a, m)
        nodes = compiled.workload["tasks"]
        # First iteration's matmul t3 must complete before next loads t4/t5.
        self.assertIn("t3", nodes[4]["depends"])
        self.assertIn("t3", nodes[5]["depends"])
        # Second MMA reads accumulator, first MMA initializes it.
        self.assertEqual(len(nodes[3]["reads"]), 2)
        self.assertEqual(len(nodes[7]["reads"]), 3)

    def test_wrong_class_kind_capability_and_route_fail(self):
        for change, error in (
            (lambda m: m["roles"].update(tensor="scratch"), "component class"),
            (lambda m: m["roles"].update(local="dram"), "storage kind"),
            (lambda m: m["routes"].update(load=["store_link"]), "endpoints"),
        ):
            p, a, m = self.example()
            change(m)
            with self.assertRaisesRegex(ValueError, error):
                p.compile(a, m)
        p, a, m = self.example()
        p.body[0].body[0].body[-1].attrs["operation"] = "unsupported.fp16"
        with self.assertRaisesRegex(ValueError, "unsupported operation"):
            p.compile(a, m)

    def test_concrete_component_and_interconnect_binding(self):
        p, a, m = self.example()
        m["roles"] = {key: a.components[value] for key, value in m["roles"].items()}
        m["routes"] = {key: [a.components[value] for value in refs] for key, refs in m["routes"].items()}
        self.assertEqual(p.compile(a, m).run()["work"]["FLOP"], 65536)

    def test_tail_rejected_in_full_tile_example(self):
        p, a, m = self.example()
        with self.assertRaisesRegex(ValueError, "multiples"):
            p.compile(a, m, parameters={"M": 17})

    def test_async_independent_compute_and_automatic_raw(self):
        p = Program("async")
        mem = p.role("mem", Storage, kind="memory")
        buf = p.role("buf", Storage, kind="buffer")
        comp = p.role("comp", Compute)
        load = p.route("load", mem, buf)
        source = p.tensor("a", (16, 16), "fp16", mem, initialized=True)
        target = p.tensor("b", (16, 16), "fp16", buf)
        out = p.tensor("c", (16, 16), "fp32", buf)
        p.copy(source, target, route=load, stream="main")
        p.compute(comp, "matmul.fp16", writes=[out], work=100, work_unit="FLOP", stream="main")
        p.compute(
            comp, "matmul.fp16", reads=[target], writes=[out], work=200, work_unit="FLOP", stream="main"
        )
        a = EXAMPLE["make_architecture"]()
        result = p.compile(
            a, dict(roles={"mem": "dram", "buf": "scratch", "comp": "matrix"}, routes={"load": ["load_link"]})
        )
        rows = result.plan["tasks"]
        self.assertEqual(rows[1]["completion_dependencies"], [])
        self.assertIn("t0", rows[2]["completion_dependencies"])
        events = {e["id"]: e for e in result.run()["trace"]}
        self.assertEqual(events["t1:compute"]["start"], 0)
        self.assertGreaterEqual(events["t2:compute"]["start"], events["t0:hop:0:latency"]["end"])

    def test_partial_read_aliases_are_supported(self):
        p = Program("aliases")
        buf = p.role("buf", Storage, kind="buffer")
        comp = p.role("comp", Compute)
        t = p.tensor("x", (16,), "fp32", buf, initialized=True)
        p.compute(comp, "matmul.fp16", reads=[t[:8]], work=1, work_unit="FLOP")
        p.compute(comp, "matmul.fp16", reads=[t[4:12]], work=1, work_unit="FLOP")
        compiled = p.compile(
            EXAMPLE["make_architecture"](), dict(roles={"buf": "scratch", "comp": "matrix"}, routes={})
        )
        self.assertEqual(compiled.plan["reserved_bytes"]["scratch"], 64)
        self.assertEqual(compiled.run()["work"]["FLOP"], 2)

    def test_declared_unused_capacity_is_reserved(self):
        p, a, m = self.example()
        p.tensor("unused", (65536,), "fp32", p.roles["local"])
        with self.assertRaisesRegex(ValueError, "allocations exceed"):
            p.compile(a, m)

    def test_foreign_tensor_event_and_register_class(self):
        p = Program("one")
        q = Program("two")
        unit = p.role("unit", Compute)
        q_unit = q.role("unit", Compute)
        event = q.compute(q_unit, "add.fp32", work=1)
        with self.assertRaisesRegex(ValueError, "this program"):
            p.compute(unit, "add.fp32", work=1, depends=[event])
        role = p.role("register", Register)
        self.assertIs(role.component_type, Register)

    def test_no_uninitialized_accumulator(self):
        p, a, m = self.example()
        p.body[0].body[0].body[-1].attrs["accumulate"] = True
        with self.assertRaisesRegex(ValueError, "uninitialized"):
            p.compile(a, m)

    def test_simulator_accepts_program(self):
        from types import SimpleNamespace

        from archsearch.simulation.runtime import Simulator

        p, a, m = self.example()
        self.assertEqual(Simulator(SimpleNamespace(architecture=a)).run(p, m)["work"]["FLOP"], 65536)

    def test_double_buffer_slot_reuse_and_rank_reduction(self):
        p = Program("pingpong")
        mem = p.role("mem", Storage, kind="memory")
        buf = p.role("buf", Storage, kind="buffer")
        comp = p.role("comp", Compute)
        load = p.route("load", mem, buf)
        source = p.tensor("source", (3, 16, 16), "fp16", mem, initialized=True)
        slots = p.tensor("slots", (2, 16, 16), "fp16", buf)
        out = p.tensor("out", (16, 16), "fp32", buf)
        with p.loop("tiles", 3) as i:
            p.copy(source[i, :, :], slots[i % 2, :, :], route=load)
            p.matmul(
                comp, slots[i % 2, :, :], slots[i % 2, :, :], out, operation="matmul.fp16", accumulate=i > 0
            )
        compiled = p.compile(
            EXAMPLE["make_architecture"](),
            dict(roles={"mem": "dram", "buf": "scratch", "comp": "matrix"}, routes={"load": ["load_link"]}),
        )
        tasks = compiled.workload["tasks"]
        self.assertEqual(tasks[2]["depends"], [])
        self.assertIn("t1", tasks[4]["depends"])
        self.assertEqual(compiled.plan["reserved_bytes"]["scratch"], 2048)
        self.assertEqual(compiled.run()["work"]["FLOP"], 3 * 2 * 16**3)
