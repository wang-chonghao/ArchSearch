import unittest

from archsearch.simulation.engine import simulate
from tests.helpers import example, plan


class SimulationTests(unittest.TestCase):
    def test_async_overlap_and_dependency(self):
        result = simulate(plan(*example()))
        events = {e["id"]: e for e in result["trace"]}
        self.assertEqual(events["independent:compute"]["start"], 0)
        self.assertGreaterEqual(events["add:compute"]["start"], events["load_A:hop:2:latency"]["end"])
        self.assertTrue(result["resource_lower_bound_seconds"] is None or result["seconds"] >= result["resource_lower_bound_seconds"])
        self.assertTrue(all(r["utilization"] <= 1 for r in result["resources"].values()))

    def test_sync_blocks_stream(self):
        a, w, m = example()
        w["tasks"][0]["mode"] = "sync"
        result = simulate(plan(a, w, m))
        events = {e["id"]: e for e in result["trace"]}
        self.assertEqual(events["independent:compute"]["start"], events["load_A:hop:2:latency"]["end"])

    def test_known_service_time(self):
        result = simulate(plan(*example()))
        self.assertAlmostEqual(result["seconds"], 9.88e-7, delta=1e-18)

    def test_staging_overflow_rejected(self):
        document = plan(*example())
        document["selected_capacities"]["cache.llc"] = 1
        with self.assertRaisesRegex(ValueError, "staging exceeds"):
            simulate(document)

    def test_matmul_double_buffer_and_two_compute_units(self):
        import runpy

        from tests.helpers import ROOT

        example_fn = runpy.run_path(str(ROOT / "scripts/simulation_examples.py"))["example"]
        # Fluid service shares each hop; latency no longer holds bandwidth.
        # 2 operands: 2048/16e9 + 2*2048/32e9 + 112 ns + 16384/1e9.
        # Four operands delay first compute to 624 ns; two serial GEMMs add 32768 ns.
        for tiles, parallel, expected in ((1, False, 16.752e-6), (2, False, 33.392e-6), (2, True, 17.008e-6)):
            result = example_fn(tiles, parallel)
            self.assertAlmostEqual(result["seconds"], expected, delta=1e-15)
            self.assertTrue(result["resource_lower_bound_seconds"] is None or result["resource_lower_bound_seconds"] <= result["seconds"])
