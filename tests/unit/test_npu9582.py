import hashlib
import importlib.util
import unittest

from archsearch.archdsl import compile_architecture
from archsearch.io import read_json
from tests.helpers import ROOT

spec = importlib.util.spec_from_file_location("npu_import", ROOT / "scripts/build_npu9582_archdsl.py")
importer = importlib.util.module_from_spec(spec)
spec.loader.exec_module(importer)


class Npu9582Tests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.profile = read_json(ROOT / "architectures/NPU950DT_9582/profile.json")
        cls.dsl, cls.provenance = importer.build(cls.profile)
        cls.expanded, cls.architecture = compile_architecture(cls.dsl)

    def test_reproducible_snapshot(self):
        self.assertEqual(self.dsl, read_json(ROOT / "ArchDSL/NPU950DT_9582.json"))
        self.assertEqual(self.provenance, read_json(ROOT / "architectures/NPU950DT_9582/provenance.json"))
        self.assertEqual(
            self.expanded, read_json(ROOT / "architecture_instances/NPU950DT_9582/architecture.json")
        )
        for entry in self.profile["source"]["files"]:
            path = ROOT / "architectures/NPU950DT_9582/source" / entry["path"].split("/")[-1]
            if path.suffix in (".yaml", ".csv", ".md"):
                self.assertEqual(hashlib.sha256(path.read_bytes()).hexdigest(), entry["sha256"])

    def test_topology_and_capacity(self):
        a = self.architecture
        self.assertEqual(sum(g.template == "AIC" for g in a.groups.values()), 32)
        self.assertEqual(sum(g.template == "AIV" for g in a.groups.values()), 64)
        self.assertEqual(a.components["gm"].capacity_bytes, 96 * 1024**3)
        self.assertEqual(a.components["l2"].capacity_bytes, 128 * 1024**2)
        self.assertEqual(a.components["core0.aiv0.UB"].capacity_bytes, 248 * 1024)
        self.assertEqual(a.components["core0.aic.L0C"].capacity_bytes, 256 * 1024)
        self.assertEqual(a.components["core0.aic.cube"].capability("matmul.fp32").rate, 844800000000)
        self.assertEqual(a.components["core0.aic.cube"].capability("matmul.fp16").rate, 13516800000000)

    def test_path_caps_are_aggregate_not_per_core(self):
        for pool in self.dsl["shared_bandwidth"]:
            path = pool["id"][5:].replace("_to_", "->")
            reference = self.profile["paths"][path]
            self.assertEqual(len(pool["links"]), reference["reference_cores"])
            self.assertEqual(
                pool["bandwidth"]["total"], reference["aggregate_Bps"][str(reference["reference_cores"])]
            )
            for link_id in pool["links"]:
                self.assertEqual(
                    self.architecture.components[link_id].bandwidth.total, reference["aggregate_Bps"]["1"]
                )

    def test_physical_hierarchy_has_no_gm_core_bypass(self):
        a = self.architecture
        from archsearch.components.models import Interconnect

        links = [c for c in a.components.values() if isinstance(c, Interconnect)]
        pairs = {(c.src, c.dst) for c in links}
        self.assertIn(("gm", "l2"), pairs)
        self.assertIn(("l2", "gm"), pairs)
        self.assertFalse(
            any((src == "gm" and dst != "l2") or (dst == "gm" and src != "l2") for src, dst in pairs)
        )
        for i in range(32):
            self.assertIn(f"core{i}", a.groups)
            self.assertIn(("l2", f"core{i}.aic.L1"), pairs)
            self.assertIn((f"core{i}.aic.L0C", "l2"), pairs)
            for v in range(2):
                self.assertIn(("l2", f"core{i}.aiv{v}.UB"), pairs)
                self.assertIn((f"core{i}.aiv{v}.UB", "l2"), pairs)
        self.assertEqual(len(self.provenance["pending_link_parameters"]), 34)
