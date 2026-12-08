import runpy
import tempfile
import unittest
from pathlib import Path

from tests.helpers import ROOT


class PpuSimulationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        runner = runpy.run_path(str(ROOT / "scripts/validate_ppu_simulation.py"))
        with tempfile.TemporaryDirectory() as temporary:
            cls.results = runner["run_cases"](Path(temporary))

    def test_compute_sensitivity_matches_formula(self):
        baseline = self.results["baseline-ppu_matmul"]
        faster = self.results["tensor_2x-ppu_matmul"]
        service = (2 * 128 * 64 * 96) / (8192 * 1.3e9)
        self.assertAlmostEqual(baseline["seconds"] - faster["seconds"], service / 2, delta=1e-18)
        self.assertGreater(self.results["load_links_half-ppu_matmul"]["seconds"], baseline["seconds"])
        self.assertEqual(baseline["resources"]["link:hbm_to_llc:shared"]["bytes"], 128 * 96 * 2 + 96 * 64 * 2)

    def test_vector_resident_time_and_report_contract(self):
        for name, result in self.results.items():
            self.assertIn("bandwidth_allocations", result)
            self.assertIn("transaction_controllers", result)
            self.assertIn("resource_lower_bound_seconds", result)
            self.assertIn("statistics_contract", result)
            if name.endswith("vector_resident"):
                self.assertAlmostEqual(result["seconds"], 8192 / (128 * 1.3e9), delta=1e-18)
                self.assertAlmostEqual(result["resources"]["compute:ce0.cu0.valu"]["utilization"], 1)
            for event in result["trace"]:
                self.assertGreaterEqual(event["end"], event["start"])
