import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from tests.helpers import ROOT, example, plan


class CliTests(unittest.TestCase):
    def command(self, *extra):
        return [
            sys.executable,
            "-B",
            "-m",
            "archsearch",
            "validate",
            "--architecture",
            str(ROOT / "architectures/synthetic.json"),
            "--workload",
            str(ROOT / "workloads/async_vector.json"),
            "--mapping",
            str(ROOT / "mappings/async_vector.json"),
            *extra,
        ]

    def run_cli(self, *extra):
        env = {**os.environ, "PYTHONPATH": str(ROOT / "src"), "PYTHONUTF8": "1"}
        return subprocess.run(
            self.command(*extra), cwd=ROOT, env=env, capture_output=True, text=True, encoding="utf-8"
        )

    def test_complete_validation_and_deterministic_plan(self):
        with tempfile.TemporaryDirectory() as folder:
            target = Path(folder) / "plan.json"
            result = self.run_cli("--output", str(target))
            self.assertEqual(result.returncode, 0, result.stderr)
            output = json.loads(target.read_text(encoding="utf-8"))
            self.assertEqual(output.pop("source_sha256").keys(), {"architecture", "workload", "mapping"})
            self.assertEqual(output, plan(*example()))
            self.assertEqual(output["status"], "validated_not_simulated")
            self.assertNotIn("predicted_seconds", output)
        repeated = self.run_cli()
        self.assertEqual(repeated.returncode, 0, repeated.stderr)

    def test_input_overwrite_is_rejected(self):
        path = ROOT / "workloads/async_vector.json"
        before = path.read_bytes()
        result = self.run_cli("--output", str(path))
        self.assertEqual(result.returncode, 2)
        self.assertEqual(path.read_bytes(), before)

    def test_duplicate_json_key_is_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "bad.json"
            path.write_text('{"schema":1,"schema":2}')
            result = self.run_cli("--architecture", str(path))
            self.assertEqual(result.returncode, 2)
            self.assertIn("duplicate JSON key", result.stderr)


if __name__ == "__main__":
    unittest.main()
