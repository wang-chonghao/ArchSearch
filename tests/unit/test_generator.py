import copy
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

from archsearch.archdsl import compile_architecture
from archsearch.generator import generate
from archsearch.io import read_json
from archsearch.architecture.instance import ArchitectureInstance
from archsearch.simulation.runtime import Simulator
from tests.helpers import ROOT, example, plan


class GeneratorTests(unittest.TestCase):
    def test_dsl_expands_to_existing_architecture(self):
        expanded, architecture = compile_architecture(read_json(ROOT / "ArchDSL/synthetic.json"))
        self.assertEqual(expanded, example()[0])
        self.assertEqual(architecture.id, example()[0]["id"])

    def test_template_instances_are_independent(self):
        raw = read_json(ROOT / "ArchDSL/synthetic.json")
        raw["instances"].append(dict(id="compute.vector1", template="compute_vector0",
                                    attributes={"operations": {"add.fp32": {"rate": 42}}}))
        raw["compute_access"]["compute.vector1"] = ["buffer.scratch"]
        before = copy.deepcopy(raw)
        _, architecture = compile_architecture(raw)
        self.assertEqual(architecture.components["compute.vector1"].capability("add.fp32").rate, 42)
        self.assertEqual(architecture.components["compute.vector0"].capability("add.fp32").rate, 128e9)
        self.assertEqual(raw, before)

    def test_bad_template_and_invalid_connections_are_rejected(self):
        raw = read_json(ROOT / "ArchDSL/synthetic.json")
        raw["instances"][0]["template"] = "missing"
        with self.assertRaisesRegex(ValueError, "unknown template"):
            compile_architecture(raw)
        raw = read_json(ROOT / "ArchDSL/synthetic.json")
        raw["instances"][-1]["attributes"]["dst"] = "absent"
        with self.assertRaisesRegex(ValueError, "unknown storage endpoint"):
            compile_architecture(raw)

    def test_generate_load_bind_and_relocation(self):
        with tempfile.TemporaryDirectory() as folder:
            first = Path(folder) / "first"
            generate(ROOT / "ArchDSL/synthetic.json", first)
            relocated = Path(folder) / "relocated"
            shutil.move(str(first), relocated)
            instance = ArchitectureInstance.load(relocated)
            _, workload, mapping = example()
            self.assertEqual(Simulator(instance).plan(workload, mapping), plan(*example()))
            description = instance.describe()
            self.assertEqual(description["status"], "assembled")
            self.assertEqual(len(description["links"]), 4)
            self.assertNotIn("predicted_seconds", description)

    def test_existing_output_and_changed_artifact_are_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            output = Path(folder) / "sim"
            generate(ROOT / "architectures/synthetic.json", output)
            before = {p.name: p.read_bytes() for p in output.iterdir()}
            with self.assertRaisesRegex(ValueError, "already exists"):
                generate(ROOT / "architectures/synthetic.json", output)
            self.assertEqual(before, {p.name: p.read_bytes() for p in output.iterdir()})
            (output / "architecture.json").write_text("{}")
            with self.assertRaisesRegex(ValueError, "artifact changed"):
                ArchitectureInstance.load(output)

    def test_deterministic_generation_and_invalid_input_no_output(self):
        with tempfile.TemporaryDirectory() as folder:
            paths = [Path(folder) / key for key in ("a", "b")]
            for path in paths:
                generate(ROOT / "ArchDSL/synthetic.json", path)
            self.assertEqual({p.name: p.read_bytes() for p in paths[0].iterdir()},
                             {p.name: p.read_bytes() for p in paths[1].iterdir()})
            bad = Path(folder) / "bad.json"
            bad.write_text('{"schema": "unsupported"}')
            target = Path(folder) / "invalid"
            with self.assertRaises(ValueError):
                generate(bad, target)
            self.assertFalse(target.exists())

    def test_cli_generation_and_shared_simulator_entry(self):
        env = {**os.environ, "PYTHONPATH": str(ROOT / "src"), "PYTHONUTF8": "1"}
        with tempfile.TemporaryDirectory() as folder:
            output = Path(folder) / "sim"
            command = [sys.executable, "-B", "-m", "archsearch", "generate",
                       "--architecture", str(ROOT / "ArchDSL/synthetic.json"),
                       "--output", str(output)]
            result = subprocess.run(command, env=env, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertFalse((output / "run.py").exists())
            entry = [sys.executable, "-B", str(ROOT / "simulators/run.py")]
            result = subprocess.run(entry + ["inspect", "--instance", str(output)], cwd=folder, env=env, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(json.loads(result.stdout)["architecture"], "synthetic.single_cluster")
            bound = entry + ["plan", "--instance", str(output), "--workload", str(ROOT / "workloads/async_vector.json"),
                             "--mapping", str(ROOT / "mappings/async_vector.json")]
            result = subprocess.run(bound, cwd=folder, env=env, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(json.loads(result.stdout), plan(*example()))
            artifact = output / "architecture.json"
            before = artifact.read_bytes()
            result = subprocess.run(bound + ["--output", str(artifact)], env=env,
                                    capture_output=True, text=True)
            self.assertEqual(result.returncode, 2)
            self.assertEqual(artifact.read_bytes(), before)


if __name__ == "__main__":
    unittest.main()
