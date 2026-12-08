import copy
import unittest

from archsearch.architecture.model import Architecture
from archsearch.components.models import Register, component_catalog
from archsearch.dsl.model import Workload
from archsearch.mapping import build_plan


def fixture(register=None):
    reg = dict(id="rf", type="register", capacity_bytes=64)
    reg.update(register or {})
    architecture = dict(
        schema="archsearch.architecture.v1",
        id="reg_test",
        components=[
            reg,
            dict(id="valu", type="compute", operations={"add.fp32": {"rate": 128, "unit": "element_op/s"}}),
        ],
        compute_access={"valu": ["rf:data"]},
    )
    workload = dict(
        schema="archsearch.workload.v1",
        id="w",
        data=[dict(id=k, size_bytes=5, initialized=k == "a") for k in ("a", "b")],
        tasks=[
            dict(
                id="add",
                kind="compute",
                stream="main",
                depends=[],
                reads=["a"],
                writes=["b"],
                operation="add.fp32",
                work=1,
                work_unit="element_op",
            )
        ],
    )
    mapping = dict(
        schema="archsearch.mapping.v1",
        id="m",
        architecture="reg_test",
        workload="w",
        placements={"a": "rf", "b": "rf"},
        partitions={},
        routes={},
        bindings={"add": {"component": "valu"}},
    )
    return architecture, workload, mapping


def plan(register=None):
    a, w, m = fixture(register)
    return build_plan(Architecture.from_dict(a), Workload.from_dict(w), m)


class RegisterTests(unittest.TestCase):
    def test_independent_type_and_unknown_parameters(self):
        a = Architecture.from_dict(fixture()[0])
        rf = a.components["rf"]
        self.assertIsInstance(rf, Register)
        self.assertEqual(rf.kind, "register")
        self.assertIsNone(rf.word_bytes)
        self.assertIsNone(rf.register_count)
        self.assertIsNone(rf.bandwidth)
        self.assertIsNone(rf.latency_seconds)
        self.assertEqual(a.ports["rf:data"].resources, ("storage:rf",))
        self.assertIn("register", component_catalog())
        result = plan()
        self.assertIsNone(result["tasks"][0]["potential_constraints"][0]["bandwidth"])
        self.assertIsNone(result["tasks"][0]["potential_storage_latency_seconds"]["rf"])
        self.assertIn("bandwidth", result["unmodeled_register_properties"]["rf"])

    def test_word_size_is_not_access_width_or_allocation_grain(self):
        a = Architecture.from_dict(fixture({"word_bytes": 4})[0])
        self.assertEqual(a.components["rf"].register_count, 16)
        self.assertIsNone(a.components["rf"].allocation_granularity_bytes)
        self.assertEqual(plan({"word_bytes": 4})["reserved_bytes"]["rf"], 10)

    def test_explicit_allocation_grain_is_enforced_per_object(self):
        result = plan({"capacity_bytes": 16, "word_bytes": 4, "allocation_granularity_bytes": 8})
        self.assertEqual(result["reserved_bytes"]["rf"], 16)
        with self.assertRaisesRegex(ValueError, "capacity"):
            plan({"capacity_bytes": 12, "word_bytes": 4, "allocation_granularity_bytes": 8})
        # Unknown granularity does not silently impose word-size rounding.
        self.assertEqual(plan({"capacity_bytes": 12, "word_bytes": 4})["reserved_bytes"]["rf"], 10)

    def test_zero_latency_and_explicit_bandwidth_are_distinct_from_unknown(self):
        bw = dict(read=1000, write=500, shared=True, total=1000)
        result = plan({"bandwidth": bw, "latency_seconds": 0})
        self.assertEqual(result["tasks"][0]["potential_constraints"][0]["bandwidth"], bw)
        self.assertEqual(result["tasks"][0]["potential_storage_latency_seconds"]["rf"], 0)
        self.assertNotIn("latency_seconds", result["unmodeled_register_properties"]["rf"])

    def test_disabled_register_write_port_rejects_output(self):
        with self.assertRaisesRegex(ValueError, "write bandwidth is disabled"):
            plan({"bandwidth": dict(read=1000, write=0, shared=False)})

    def test_invalid_properties(self):
        for values in (
            {"capacity_bytes": 0},
            {"word_bytes": 0},
            {"word_bytes": True},
            {"word_bytes": 3},
            {"word_bytes": 128},
            {"allocation_granularity_bytes": -1},
            {"allocation_granularity_bytes": 128},
            {"word_bytes": 4, "allocation_granularity_bytes": 6},
            {"latency_seconds": -1},
            {"latency_seconds": float("inf")},
            {"bandwidth": dict(read=0, write=0, shared=False)},
            {"unknown": 1},
        ):
            with self.subTest(values=values), self.assertRaises(ValueError):
                Architecture.from_dict(fixture(values)[0])

    def test_optional_null_matches_omitted_and_read_write_permissions(self):
        raw = fixture()[0]
        alternate = copy.deepcopy(raw)
        alternate["components"][0].update(
            word_bytes=None, allocation_granularity_bytes=None, bandwidth=None, latency_seconds=None
        )
        self.assertEqual(Architecture.from_dict(raw), Architecture.from_dict(alternate))
        a, w, m = fixture()
        a["compute_access"] = {"valu:inputs": ["rf:data"], "valu:outputs": []}
        with self.assertRaisesRegex(ValueError, "inaccessible"):
            build_plan(Architecture.from_dict(a), Workload.from_dict(w), m)


if __name__ == "__main__":
    unittest.main()
