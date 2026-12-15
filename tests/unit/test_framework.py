import copy
import unittest

from archsearch.architecture.model import Architecture
from archsearch.dsl.model import Workload
from archsearch.policies.cache.strategies import default_policies
from tests.helpers import example, plan


class FrameworkTests(unittest.TestCase):
    def test_operation_table_and_instance_resource_identity(self):
        a, w, m = example()
        clone = copy.deepcopy(a["components"][0])
        clone["id"] = "compute.vector1"
        a["components"].append(clone)
        a["compute_access"][clone["id"]] = a["compute_access"]["compute.vector0"]
        m["bindings"]["add"]["component"] = clone["id"]
        tasks = {t["id"]: t for t in plan(a, w, m)["tasks"]}
        self.assertEqual(tasks["add"]["execution_resource"], "compute:compute.vector1")
        self.assertEqual(tasks["independent"]["execution_resource"], "compute:compute.vector0")
        self.assertEqual(tasks["add"]["exclusive_service_seconds"], 1024 / 128e9)

    def test_unsupported_operation_and_incompatible_units(self):
        for field, value, reason in [
            ("operation", "cast.fp32.fp16", "unsupported operation"),
            ("work_unit", "FLOP", "unit mismatch"),
        ]:
            a, w, m = example()
            w["tasks"][3][field] = value
            with self.assertRaisesRegex(ValueError, reason):
                plan(a, w, m)

    def test_invalid_component_fields_and_numbers(self):
        for field, value in [
            ("rate", 0),
            ("rate", float("nan")),
            ("rate", float("inf")),
            ("rate", True),
            ("unit", "bytes/s"),
        ]:
            a, _, _ = example()
            a["components"][0]["operations"]["add.fp32"][field] = value
            with self.assertRaises(ValueError):
                Architecture.from_dict(a)
        a, _, _ = example()
        a["components"][3]["cache_line_bytes"] = 128
        with self.assertRaisesRegex(ValueError, "unknown fields"):
            Architecture.from_dict(a)

    def test_unknown_and_incompatible_named_policies(self):
        for hit, miss in [("missing", "allocate_miss"), ("allocate_miss", "writeback_hit")]:
            a, _, _ = example()
            a["components"][3].update(hit_policy=hit, miss_policy=miss)
            with self.assertRaises(ValueError):
                Architecture.from_dict(a)

    def test_cache_policies_return_explicit_byte_range_actions(self):
        hit, miss = default_policies().pair("writeback_hit", "allocate_miss")
        self.assertFalse(hit.decide("read").fetch)
        self.assertTrue(hit.decide("write").dirty)
        self.assertTrue(miss.decide("read").fetch)
        self.assertTrue(miss.decide("read").allocate)
        self.assertFalse(miss.decide("write").fetch)
        self.assertTrue(miss.decide("write").dirty)
        with self.assertRaises(ValueError):
            miss.decide("atomic")

    def test_duplicate_ids_virtual_endpoint_collision_and_unknown_link(self):
        a, _, _ = example()
        a["components"].append(copy.deepcopy(a["components"][0]))
        with self.assertRaisesRegex(ValueError, "duplicate id"):
            Architecture.from_dict(a)
        a, _, _ = example()
        a["components"][5]["id"] = "storage.local.buffer"
        with self.assertRaisesRegex(ValueError, "collision"):
            Architecture.from_dict(a)
        a, _, _ = example()
        a["components"][6]["src"] = "absent"
        with self.assertRaisesRegex(ValueError, "unknown storage"):
            Architecture.from_dict(a)

    def test_shared_capacity_is_not_two_independent_capacities(self):
        a, w, m = example()
        m["partitions"]["storage.local"] = {"buffer": 12288, "cache": 12288}
        with self.assertRaisesRegex(ValueError, "shared capacity"):
            plan(a, w, m)
        a, w, m = example()
        m["partitions"]["storage.local"] = {"buffer": 4096, "cache": 12288}
        with self.assertRaisesRegex(ValueError, "reservations exceed"):
            plan(a, w, m)

    def test_disconnected_reverse_and_misbound_routes(self):
        for refs in [["link.llc_local", "link.memory_llc"], ["link.store"], ["absent"]]:
            a, w, m = example()
            m["routes"]["load"]["links"] = refs
            with self.assertRaises(ValueError):
                plan(a, w, m)

    def test_shared_bandwidth_and_latencies_retained_as_potential_constraints(self):
        tasks = {t["id"]: t for t in plan(*example())["tasks"]}
        constraints = {c["resource"]: c for c in tasks["load_A"]["potential_constraints"]}
        self.assertIn("shared_link:memory.main:memory_bus", constraints)
        self.assertIn("shared_storage:storage.local", constraints)
        self.assertEqual(tasks["load_A"]["link_latency_seconds"]["link.memory_llc"], 100e-9)
        self.assertEqual(tasks["load_A"]["cache_policies"]["cache.llc"]["miss"], "allocate_miss")
        self.assertNotIn("duration_seconds", tasks["load_A"])

    def test_async_submission_does_not_complete_data(self):
        a, w, m = example()
        w["tasks"] = [t for t in w["tasks"] if t["kind"] != "wait"]
        with self.assertRaisesRegex(ValueError, "uninitialized read"):
            plan(a, w, m)
        w["tasks"][0]["mode"] = "sync"
        plan(a, w, m)

    def test_async_overlap_and_wait_completion_edges(self):
        tasks = {t["id"]: t for t in plan(*example())["tasks"]}
        self.assertEqual(tasks["independent"]["completion_dependencies"], [])
        self.assertEqual(tasks["independent"]["submit_after"], "load_A")
        self.assertIn("load_A", tasks["wait_A"]["completion_dependencies"])
        self.assertIn("wait_A", tasks["add"]["completion_dependencies"])

    def test_dependency_cycles_unknown_waits_and_future_stream_deadlock(self):
        for deps in [["absent"], ["add"], ["load_A"]]:
            _, w, _ = example()
            w["tasks"][0]["depends"] = deps
            with self.assertRaises(ValueError):
                Workload.from_dict(w)
        _, w, _ = example()
        w["tasks"][2]["for"] = ["absent"]
        with self.assertRaisesRegex(ValueError, "unknown dependency"):
            Workload.from_dict(w)

    def test_unordered_overwrite_is_rejected_even_for_initialized_data(self):
        _, w, _ = example()
        other = copy.deepcopy(w["tasks"][1])
        other.update(id="other", stream="other")
        w["tasks"].append(other)
        with self.assertRaisesRegex(ValueError, "unordered data hazard"):
            Workload.from_dict(w)

    def test_placement_binding_identity_and_compute_access_validation(self):
        a, w, m = example()
        m["workload"] = "different"
        with self.assertRaisesRegex(ValueError, "identity mismatch"):
            plan(a, w, m)
        a, w, m = example()
        m["placements"]["stageA"] = "cache.llc"
        with self.assertRaisesRegex(ValueError, "pin data"):
            plan(a, w, m)
        a, w, m = example()
        a["compute_access"]["compute.vector0"] = ["buffer.scratch"]
        with self.assertRaisesRegex(ValueError, "inaccessible"):
            plan(a, w, m)


if __name__ == "__main__":
    unittest.main()
