import importlib.util
import tempfile
import unittest
from copy import deepcopy
from pathlib import Path

from archsearch.architecture.instance import ArchitectureInstance
from tests.helpers import ROOT, example

spec = importlib.util.spec_from_file_location("editor_server", ROOT / "frontend/server.py")
server = importlib.util.module_from_spec(spec)
spec.loader.exec_module(server)


class FrontendTests(unittest.TestCase):
    def test_catalog_uses_class_owned_ports(self):
        entries = server.catalog()
        self.assertEqual(
            set(entries), {"compute", "register", "buffer", "cache", "memory", "buffer_cache", "interconnect"}
        )
        self.assertEqual(entries["compute"]["ports"][0]["name"], "inputs")

    def test_validation_preserves_input_and_rejects_bad_link(self):
        raw = example()[0]
        saved = deepcopy(raw)
        self.assertEqual(server.validate(raw)["document"], raw)
        self.assertEqual(raw, saved)
        next(c for c in raw["components"] if c["type"] == "interconnect")["dst"] = "missing"
        with self.assertRaises(ValueError):
            server.validate(raw)

    def test_generate_independent_verified_candidates(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            first = server.generate_candidate(example()[0], "smoke", root)
            second = server.generate_candidate(example()[0], "smoke", root)
            self.assertNotEqual(first["path"], second["path"])
            instance = ArchitectureInstance.load(first["path"])
            self.assertEqual(instance.architecture.id, example()[0]["id"])
            self.assertTrue(Path(first["path"]).is_relative_to(root))

    def test_output_name_cannot_escape(self):
        for name in ("../escape", "a/b", "", "a" * 65):
            with self.assertRaises(ValueError):
                server.generate_candidate(example()[0], name)
