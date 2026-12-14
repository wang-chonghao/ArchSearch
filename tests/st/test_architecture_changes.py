import runpy
import tempfile
import unittest
from pathlib import Path

from tests.helpers import ROOT


class ArchitectureChangeTests(unittest.TestCase):
    def test_analytic_architecture_changes(self):
        run = runpy.run_path(str(ROOT / "scripts/validate_architecture_changes.py"))["run_checks"]
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory)
            results = run(output)
            self.assertEqual(len(results), 29)
            self.assertTrue(all(row["passed"] for row in results))
            self.assertEqual(len(list(output.glob("*.json"))), 30)
            self.assertEqual(results, run())
