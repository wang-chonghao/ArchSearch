import copy
import tempfile
from pathlib import Path
import unittest

from archsearch.archdsl import compile_architecture
from archsearch.architecture.model import Architecture
from archsearch.architecture.instance import ArchitectureInstance
from archsearch.components.models import component_catalog
from archsearch.generator import generate
from archsearch.io import read_json
from tests.helpers import ROOT, example, plan


def hierarchy():
    return read_json(ROOT / "ArchDSL/two_ce.json")


class PortGroupTests(unittest.TestCase):
    def test_class_catalog_and_buffer_cache_resource_identity(self):
        catalog = component_catalog()
        self.assertEqual([p["name"] for p in catalog["compute"]["ports"]], ["inputs", "outputs"])
        a = Architecture.from_dict(example()[0])
        self.assertEqual(a.ports["storage.local:buffer"].endpoint, "storage.local.buffer")
        for port in ("buffer", "cache"):
            self.assertIn("shared_storage:storage.local", a.ports["storage.local:" + port].resources)
        self.assertEqual(
            a.ports["compute.vector0:inputs"].resources, a.ports["compute.vector0:outputs"].resources
        )

    def test_nested_groups_are_independent_but_l2_is_shared(self):
        expanded, a = compile_architecture(hierarchy())
        self.assertEqual(len(a.groups), 6)
        self.assertEqual(a.groups["ce0.cu0"].parent, "ce0")
        self.assertEqual(a.port_aliases["ce0:cu0_tsm"], "ce0.cu0.tsm:data")
        self.assertEqual(a.components["ce0.down0"].src, a.components["ce0.down1"].src)
        self.assertEqual(a.components["ce0.down0"].src, "ce0.l2")
        self.assertNotEqual(a.components["ce0.down0"].src, a.components["ce1.down0"].src)
        self.assertNotEqual(a.ports["ce0.cu0.tsm:data"].resources, a.ports["ce0.cu1.tsm:data"].resources)
        self.assertEqual(a.link_ports["ce0.down0"], ("ce0.l2:data", "ce0.cu0.tsm:data"))
        self.assertEqual(set(a.bandwidth_ports), {"memory:memory_bus", "ce0.l2:l2_bus", "ce1.l2:l2_bus"})
        b = Architecture.from_dict(expanded)
        self.assertEqual(a, b)

    def test_generator_retains_hierarchy_and_ports(self):
        with tempfile.TemporaryDirectory() as folder:
            output = Path(folder) / "arch"
            generate(ROOT / "ArchDSL/two_ce.json", output)
            description = ArchitectureInstance.load(output).describe()
            self.assertEqual(len(description["groups"]), 6)
            self.assertEqual(description["port_aliases"]["ce1:cu1_tsm"], "ce1.cu1.tsm:data")
            self.assertFalse((output / "run.py").exists())

    def test_legacy_and_explicit_ports_produce_identical_plans(self):
        a, w, m = example()
        expected = plan(a, w, m)
        for component in a["components"]:
            if component["type"] == "interconnect":
                for key in ("src", "dst"):
                    ref = component[key]
                    component[key] = (
                        "storage.local:" + ref.rsplit(".", 1)[1]
                        if ref.startswith("storage.local.")
                        else ref + ":data"
                    )
        a["compute_access"] = {
            unit + ":" + port: ["storage.local:buffer", "buffer.scratch:data"]
            for unit in a["compute_access"]
            for port in ("inputs", "outputs")
        }
        self.assertEqual(plan(a, w, m), expected)

    def test_compute_read_write_access_remains_separate(self):
        a, w, m = example()
        refs = a["compute_access"].pop("compute.vector0")
        a["compute_access"]["compute.vector0:inputs"] = refs
        a["compute_access"]["compute.vector0:outputs"] = []
        with self.assertRaisesRegex(ValueError, "inaccessible"):
            plan(a, w, m)

    def test_link_to_compute_port_and_unknown_port_are_rejected(self):
        for endpoint in ("compute.vector0:inputs", "memory.main:missing"):
            a = example()[0]
            next(c for c in a["components"] if c["type"] == "interconnect")["dst"] = endpoint
            with self.assertRaises(ValueError):
                Architecture.from_dict(a)

    def test_recursive_template_and_bad_group_port_are_rejected(self):
        d = hierarchy()
        d["templates"]["CU"]["instances"].append(dict(id="recursive", template="CE"))
        with self.assertRaisesRegex(ValueError, "recursive group"):
            compile_architecture(d)
        d = hierarchy()
        d["templates"]["CU"]["ports"]["tsm"] = "missing:data"
        with self.assertRaisesRegex(ValueError, "unknown storage endpoint"):
            compile_architecture(d)

    def test_alias_cycles_external_targets_and_group_ownership_are_rejected(self):
        expanded, _ = compile_architecture(hierarchy())
        for target in ("ce0:cu0_tsm", "ce1.cu0.tsm:data"):
            invalid = copy.deepcopy(expanded)
            invalid["port_aliases"]["ce0:cu0_tsm"] = target
            with self.assertRaises(ValueError):
                Architecture.from_dict(invalid)
        invalid = copy.deepcopy(expanded)
        invalid["groups"]["ce0"]["members"].append("ce1.cu0.tsm")
        with self.assertRaisesRegex(ValueError, "multiple group owners"):
            Architecture.from_dict(invalid)

    def test_duplicate_aliases_cannot_grant_extra_access(self):
        expanded, _ = compile_architecture(hierarchy())
        expanded["compute_access"]["ce0.cu0.vector:inputs"] = ["ce0:cu0_tsm", "ce0.cu0.tsm:data"]
        with self.assertRaisesRegex(ValueError, "duplicate storage"):
            Architecture.from_dict(expanded)

    def test_group_exposed_compute_ports_can_bind_operands(self):
        d = hierarchy()
        d["templates"]["CU"]["compute_access"] = {}
        d["templates"]["CE"]["compute_access"] = {
            unit + ":" + port: [unit + ":tsm"] for unit in ("cu0", "cu1") for port in ("inputs", "outputs")
        }
        _, a = compile_architecture(d)
        self.assertEqual(a.compute_port_access["ce0.cu0.vector:inputs"], ("ce0.cu0.tsm",))


if __name__ == "__main__":
    unittest.main()
