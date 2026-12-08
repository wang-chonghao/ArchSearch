import unittest

from archsearch.architecture import Architecture
from archsearch.components import Bandwidth
from tests.helpers import example, plan


def shared(read=100, write=50, total=100):
    return dict(read=read, write=write, shared=True, total=total)


def independent(read=100, write=50):
    return dict(read=read, write=write, shared=False)


def task_constraints(result, task):
    entry = next(t for t in result["tasks"] if t["id"] == task)
    return {c["resource"]: c for c in entry["potential_constraints"]}


class BandwidthTests(unittest.TestCase):
    def test_asymmetric_independent_and_shared_profiles(self):
        for raw in [shared(), independent(), independent(100, 0), independent(0, 50), shared(total=20)]:
            with self.subTest(raw=raw):
                profile = Bandwidth.from_dict(raw)
                self.assertEqual(profile.to_dict(), raw)
                self.assertEqual(profile.read, raw["read"])
                self.assertEqual(profile.write, raw["write"])

    def test_invalid_profiles_are_rejected(self):
        invalid = [
            100,
            {},
            dict(read=100, write=50),
            dict(read=100, write=50, shared=True),
            {**independent(), "total": 100},
            {**independent(), "total": None},
            independent(0, 0),
            {**shared(), "surprise": 100},
        ]
        invalid += [{**shared(), "shared": flag} for flag in [0, 1, "true", None]]
        invalid += [
            {**shared(), field: value}
            for field in ("read", "write", "total")
            for value in [-1, True, "100", float("inf"), float("nan"), None]
        ]
        invalid.append(shared(total=0))
        for raw in invalid:
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                Bandwidth.from_dict(raw)
        with self.assertRaises(ValueError):
            Bandwidth(100, 50, False, 100)

    def test_all_component_and_pool_profiles_use_same_validation(self):
        a, _, _ = example()
        fields = [
            (i, field)
            for i, c in enumerate(a["components"])
            for field in ("bandwidth", "buffer_bandwidth", "cache_bandwidth", "shared_bandwidth")
            if field in c
        ]
        for i, field in fields:
            with self.subTest(component=i, field=field):
                a, _, _ = example()
                a["components"][i][field] = independent()
                component = Architecture.from_dict(a).components[a["components"][i]["id"]]
                self.assertEqual(getattr(component, field).to_dict(), independent())
                a["components"][i][field] = 100
                with self.assertRaises(ValueError):
                    Architecture.from_dict(a)
        a, _, _ = example()
        a["shared_bandwidth"][0]["bandwidth"] = independent()
        self.assertEqual(Architecture.from_dict(a).shared_bandwidth[0].bandwidth.to_dict(), independent())
        a["shared_bandwidth"][0]["bandwidth"] = 100
        with self.assertRaises(ValueError):
            Architecture.from_dict(a)

    def test_load_and_store_use_local_storage_port_directions(self):
        a, w, m = example()
        a["components"][2]["bandwidth"] = shared()
        result = plan(a, w, m)
        load = task_constraints(result, "load_A")
        store = task_constraints(result, "store_B")
        self.assertEqual(load["storage:memory.main"]["accesses"], ["read"])
        self.assertEqual(load["storage:storage.local.buffer"]["accesses"], ["write"])
        self.assertEqual(store["storage:storage.local.buffer"]["accesses"], ["read"])
        self.assertEqual(store["storage:memory.main"]["accesses"], ["write"])
        self.assertEqual(load["storage:memory.main"]["bandwidth"], shared())
        self.assertEqual(store["storage:memory.main"]["bandwidth"], shared())
        cache = load["storage:cache.llc"]
        self.assertEqual(cache["accesses"], ["read", "write"])
        self.assertTrue(cache["policy_dependent"])

    def test_link_pools_keep_one_identity_across_read_write_traffic(self):
        for profile in [shared(), independent()]:
            a, w, m = example()
            a["shared_bandwidth"][0]["bandwidth"] = profile
            result = plan(a, w, m)
            load = task_constraints(result, "load_A")
            store = task_constraints(result, "store_B")
            self.assertEqual(load["link:link.memory_llc"]["access"], "read")
            self.assertEqual(store["link:link.store"]["access"], "write")
            for constraints, access, link in [
                (load, "read", "link.memory_llc"),
                (store, "write", "link.store"),
            ]:
                pool = constraints["shared_link:memory_bus"]
                self.assertEqual(pool["bandwidth"], profile)
                self.assertEqual(pool["access"], access)
                self.assertEqual(pool["links"], [link])

    def test_buffer_cache_side_sharing_is_separate_from_read_write_sharing(self):
        a, w, m = example()
        hybrid = a["components"][4]
        hybrid["buffer_bandwidth"] = independent()
        hybrid["cache_bandwidth"] = independent()
        hybrid["shared_bandwidth"] = shared()
        constraints = task_constraints(plan(a, w, m), "load_A")
        self.assertFalse(constraints["storage:storage.local.buffer"]["bandwidth"]["shared"])
        pool = constraints["shared_storage:storage.local"]
        self.assertTrue(pool["bandwidth"]["shared"])
        self.assertEqual(
            [p["endpoint"] for p in pool["members"]], ["storage.local.cache", "storage.local.buffer"]
        )
        self.assertEqual(pool["members"][1]["accesses"], ["write"])
        del hybrid["shared_bandwidth"]
        self.assertNotIn("shared_storage:storage.local", task_constraints(plan(a, w, m), "load_A"))

    def test_disabled_ports_are_rejected_for_transfers_and_compute(self):
        for index, field, profile in [
            (2, "bandwidth", independent(0, 100)),  # source read
            (4, "buffer_bandwidth", independent(100, 0)),  # destination write
            (4, "shared_bandwidth", independent(100, 0)),  # shared destination port
            (5, "bandwidth", independent(100, 0)),  # compute output
            (6, "bandwidth", independent(0, 100)),  # load link
            (9, "bandwidth", independent(100, 0)),  # store link
        ]:
            a, w, m = example()
            a["components"][index][field] = profile
            with self.subTest(index=index, field=field), self.assertRaisesRegex(ValueError, "disabled"):
                plan(a, w, m)
        a, w, m = example()
        a["shared_bandwidth"][0]["bandwidth"] = independent(100, 0)
        with self.assertRaisesRegex(ValueError, "write bandwidth is disabled"):
            plan(a, w, m)

    def test_compute_preserves_operand_port_constraints(self):
        constraints = task_constraints(plan(*example()), "add")
        self.assertEqual(constraints["storage:storage.local.buffer"]["accesses"], ["read", "write"])
        self.assertIn("shared_storage:storage.local", constraints)

    def test_route_traffic_class_is_explicit_and_independent_of_async(self):
        a, w, m = example()
        async_tasks = plan(a, w, m)["tasks"]
        w["tasks"][0]["mode"] = "sync"
        sync_tasks = plan(a, w, m)["tasks"]
        self.assertEqual(async_tasks[0]["potential_constraints"], sync_tasks[0]["potential_constraints"])
        for access in [None, "async", "reverse", 0]:
            m["routes"]["load"]["access"] = access
            with self.assertRaisesRegex(ValueError, "route access"):
                plan(a, w, m)
        del m["routes"]["load"]["access"]
        with self.assertRaisesRegex(ValueError, "missing fields"):
            plan(a, w, m)


if __name__ == "__main__":
    unittest.main()
