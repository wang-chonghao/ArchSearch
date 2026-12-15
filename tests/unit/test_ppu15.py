import hashlib
import importlib.util
from pathlib import Path
import tempfile
import unittest

from archsearch.archdsl import compile_architecture
from archsearch.architecture.instance import ArchitectureInstance
from archsearch.architecture.model import Architecture
from archsearch.components.models import Cache, Compute
from archsearch.generator import generate
from archsearch.io import read_json
from archsearch.policies.cache.strategies import default_policies
from archsearch.simulation.runtime import Simulator
from tests.helpers import ROOT, example

spec = importlib.util.spec_from_file_location("ppu15_import", ROOT / "scripts/build_ppu15_archdsl.py")
importer = importlib.util.module_from_spec(spec)
spec.loader.exec_module(importer)


class Ppu15Tests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dsl, cls.provenance = importer.build(ROOT / "architectures/ppu15/source/device.cfg")
        cls.expanded, cls.architecture = compile_architecture(cls.dsl)

    def test_frozen_sources_and_repeatable_import(self):
        source = ROOT / "architectures/ppu15/source"
        for entry in read_json(source / "manifest.json")["files"].values():
            self.assertEqual(
                hashlib.sha256((source / entry["snapshot"]).read_bytes()).hexdigest(), entry["sha256"]
            )
        self.assertEqual(self.dsl, read_json(ROOT / "ArchDSL/ppu15.json"))
        self.assertEqual(self.provenance, read_json(ROOT / "architectures/ppu15/provenance.json"))

    def test_topology_and_shared_resources(self):
        a = self.architecture
        self.assertEqual(self.provenance["cus_per_ce"], [4] * 9 + [3])
        self.assertEqual(sum(g.template == "CU" for g in a.groups.values()), 39)
        self.assertEqual(sum(g.template == "CE" for g in a.groups.values()), 10)
        self.assertEqual(sum(isinstance(c, Compute) for c in a.components.values()), 39 * 4)
        self.assertEqual(sum(isinstance(c, Cache) for c in a.components.values()), 1 + 10 + 39)
        self.assertEqual(len(a.bandwidth_ports["llc:fabric"].links), 20)
        self.assertFalse(self.expanded.get("shared_bandwidth"))
        self.assertEqual(a.bandwidth_ports["llc:fabric"].id, "llc:fabric")
        self.assertIsNone(a.bandwidth_ports["llc:fabric"].model)
        self.assertEqual(a.components["ce0.to_cu0_tsm"].src, a.components["ce0.to_cu3_kvd"].src)
        self.assertNotEqual(a.components["ce0.to_cu0_tsm"].src, a.components["ce1.to_cu0_tsm"].src)
        self.assertNotIn("ce9.cu3.tsm", a.components)

    def test_register_resident_cu_topology(self):
        a = self.architecture
        for unit, stores in a.compute_access.items():
            prefix = unit.rsplit(".", 1)[0]
            self.assertEqual(stores, (f"{prefix}.register",))
            for endpoint in ("tsm", "kvd"):
                read = a.components[f"{prefix}.{endpoint}_to_register"]
                write = a.components[f"{prefix}.register_to_{endpoint}"]
                self.assertEqual(read.dst, f"{prefix}.register")
                self.assertEqual(read.src, f"{prefix}.{endpoint}")
                self.assertEqual((write.src, write.dst), (read.dst, read.src))
                self.assertEqual(read.bandwidth.write, 0)
                self.assertEqual(write.bandwidth.read, 0)

    def test_exact_unit_conversions_and_aggregate_peaks(self):
        a = self.architecture
        self.assertEqual(a.components["hbm"].capacity_bytes, 144 * 1024**3)
        self.assertEqual(a.components["hbm"].bandwidth.total, 3.2e12)
        self.assertEqual(a.components["llc"].bandwidth.total, 2048 * 1.3e9)
        l2 = a.components["ce0.l2"]
        self.assertEqual(l2.bandwidth.total, 1024 * 1.3e9)
        self.assertEqual(l2.bandwidth.write, 256 * 1.3e9)
        self.assertEqual(a.components["to_ce0"].bandwidth.read, 256 * 1.3e9)
        self.assertEqual(a.components["to_ce0"].bandwidth.write, 0)
        cube = a.components["ce0.cu0.cube"].capability("matmul.float16.float32")
        self.assertEqual(cube.rate * 39, 8192 * 1.3e9 * 39)
        self.assertEqual(a.components["ce0.cu0.valu"].capability("fma.float32").rate, 128 * 1.3e9)
        self.assertAlmostEqual(l2.latency_seconds, 30 / 1.3e9)
        self.assertEqual(a.components["ce0.to_cu0_tsm"].latency_seconds, 0)

    def test_known_gaps_do_not_gain_invented_resources(self):
        a = self.architecture
        self.assertEqual(a.compute_access["ce0.cu0.valu"], ("ce0.cu0.register",))
        self.assertFalse(any("aiu" in c for c in a.components))
        self.assertEqual(a.components["ce0.cu0.register"].register_count, 131072)
        self.assertIsNone(a.components["ce0.cu0.register"].bandwidth)
        self.assertIsNone(a.components["ce0.cu0.register"].latency_seconds)
        self.assertEqual(self.provenance["register_capacity_bytes_per_cu"], 524288)
        self.assertTrue(self.provenance["omitted_operations"])
        self.assertEqual(a.components["ce0.cu0.kvd"].miss_policy, "writethrough_miss")

    def test_writethrough_decisions_are_not_writeback(self):
        hit, miss = default_policies().pair("writethrough_hit", "writethrough_miss")
        self.assertTrue(miss.decide("read").fetch)
        self.assertTrue(miss.decide("read").allocate)
        for policy in (hit, miss):
            action = policy.decide("write")
            self.assertTrue(action.forward_write)
            self.assertTrue(action.invalidate)
            self.assertFalse(action.dirty)
            self.assertFalse(action.allocate)
            with self.assertRaises(ValueError):
                policy.decide("atomic")

    def test_negative_storage_latency_rejected_and_default_preserved(self):
        raw = example()[0]
        a = Architecture.from_dict(raw)
        self.assertEqual(a.components["memory.main"].latency_seconds, 0)
        next(c for c in raw["components"] if c["id"] == "memory.main")["latency_seconds"] = -1
        with self.assertRaises(ValueError):
            Architecture.from_dict(raw)

    def test_generated_instance_binds_async_loads_and_matmul(self):
        # Python-defined smoke workload, not a new workload-language implementation.
        sizes = {
            "A": 128 * 96 * 2,
            "B": 96 * 64 * 2,
            "localA": 128 * 96 * 2,
            "localB": 96 * 64 * 2,
            "C": 128 * 64 * 4,
        }
        workload = dict(
            schema="archsearch.workload.v1",
            id="ppu15_smoke",
            data=[dict(id=k, size_bytes=v, initialized=k in ("A", "B")) for k, v in sizes.items()],
            tasks=[
                dict(
                    id="loadA",
                    kind="transfer",
                    stream="main",
                    depends=[],
                    src="A",
                    dst="localA",
                    mode="async",
                ),
                dict(
                    id="loadB",
                    kind="transfer",
                    stream="main",
                    depends=[],
                    src="B",
                    dst="localB",
                    mode="async",
                ),
                dict(
                    id="mma",
                    kind="compute",
                    stream="main",
                    depends=["loadA", "loadB"],
                    reads=["localA", "localB"],
                    writes=["C"],
                    operation="matmul.float16.float32",
                    work=2 * 128 * 64 * 96,
                    work_unit="FLOP",
                ),
            ],
        )
        mapping = dict(
            schema="archsearch.mapping.v1",
            id="smoke",
            architecture="ppu15",
            workload="ppu15_smoke",
            partitions={},
            placements={k: "hbm" if k in ("A", "B") else "ce0.cu0.register" for k in sizes},
            routes={
                "load": dict(
                    access="read", links=["hbm_to_llc", "to_ce0", "ce0.to_cu0_tsm", "ce0.cu0.tsm_to_register"]
                )
            },
            bindings={
                "loadA": {"route": "load"},
                "loadB": {"route": "load"},
                "mma": {"component": "ce0.cu0.cube"},
            },
        )
        # TSM is an explicit staging buffer, so its register copy is a task.
        mapping["routes"]["load"]["links"].pop()
        mapping["routes"]["register_load"] = {"access": "read", "links": ["ce0.cu0.tsm_to_register"]}
        for operand in ("A", "B"):
            staged = "staged" + operand
            workload["data"].append({"id": staged, "size_bytes": sizes[operand], "initialized": False})
            mapping["placements"][staged] = "ce0.cu0.tsm"
            next(t for t in workload["tasks"] if t["id"] == "load" + operand)["dst"] = staged
            workload["tasks"].insert(
                -1,
                {
                    "id": "register" + operand,
                    "kind": "transfer",
                    "stream": "main",
                    "depends": ["load" + operand],
                    "src": staged,
                    "dst": "local" + operand,
                    "mode": "async",
                },
            )
            mapping["bindings"]["register" + operand] = {"route": "register_load"}
        workload["tasks"][-1]["depends"] = ["registerA", "registerB"]
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "ppu15"
            generate(ROOT / "ArchDSL/ppu15.json", output)
            result = Simulator(ArchitectureInstance.load(output)).plan(workload, mapping)
        self.assertEqual(result["status"], "validated_not_simulated")
        self.assertEqual(set(result["tasks"][-1]["completion_dependencies"]), {"registerA", "registerB"})
        self.assertAlmostEqual(
            result["tasks"][-1]["exclusive_service_seconds"], (2 * 128 * 64 * 96) / (8192 * 1.3e9)
        )
        latencies = result["tasks"][0]["potential_storage_latency_seconds"]
        self.assertAlmostEqual(latencies["hbm"], 300 / 1.3e9)
        self.assertAlmostEqual(latencies["llc"], 100 / 1.3e9)
        self.assertAlmostEqual(latencies["ce0.l2"], 30 / 1.3e9)
        self.assertNotIn("predicted_seconds", result)


if __name__ == "__main__":
    unittest.main()
