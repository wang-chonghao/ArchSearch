import unittest
from copy import deepcopy

from archsearch.models.cache import create_cache
from archsearch.simulation.engine import simulate
from tests.helpers import example, plan


class CacheModelTests(unittest.TestCase):
    def test_lru_touch_and_byte_eviction(self):
        cache = create_cache("lru", 10)
        cache.fill("a", 4)
        cache.fill("b", 4)
        self.assertTrue(cache.lookup("a"))
        cache.fill("c", 5)
        self.assertFalse(cache.lookup("b"))
        self.assertTrue(cache.lookup("a"))
        self.assertEqual(cache.used, 9)
        self.assertEqual(cache.evictions, 1)
        cache.fill("large", 11)
        self.assertFalse(cache.lookup("large"))
        self.assertEqual(cache.used, 9)

    def test_always_miss_and_empty_partition(self):
        for policy, capacity in (("always_miss", 10), ("lru", 0)):
            cache = create_cache(policy, capacity)
            cache.fill("a", 4)
            self.assertFalse(cache.lookup("a"))
            self.assertEqual(cache.used, 0)

    def test_unknown_policy_rejected(self):
        with self.assertRaises(ValueError):
            create_cache("unknown", 10)
        a, w, m = example()
        next(c for c in a["components"] if c["type"] == "cache")["replacement_policy"] = "unknown"
        with self.assertRaises(ValueError):
            plan(a, w, m)

    def test_runtime_hit_and_run_isolation(self):
        a, w, m = example()
        for component in a["components"]:
            if component["type"] in ("cache", "buffer_cache"):
                component["replacement_policy"] = "lru"
        w["tasks"] = w["tasks"][:1]
        second = deepcopy(w["tasks"][0])
        second.update(id="again", depends=["load_A"])
        w["tasks"].append(second)
        m["bindings"] = {"load_A": {"route": "load"}, "again": {"route": "load"}}
        document = plan(a, w, m)
        first, repeated = simulate(document), simulate(document)
        self.assertEqual(first, repeated)
        self.assertEqual(first["caches"]["storage.local.cache"]["hits"], 1)
        self.assertEqual(first["resources"]["link:link.memory_llc:shared"]["bytes"], 4096)
        self.assertEqual(first["resources"]["link:link.local_buffer:shared"]["bytes"], 8192)
        self.assertAlmostEqual(first["seconds"], 754e-9, delta=1e-18)

    def test_write_invalidates_cached_identity(self):
        from archsearch.models.cache.runtime import CacheRuntime

        document = plan(*example())
        document["cache_models"]["cache.llc"] = "lru"
        runtime = CacheRuntime(document)
        read = document["tasks"][0]
        runtime.begin(read)
        runtime.complete(read)
        self.assertIn("A", runtime.caches["cache.llc"].entries)
        runtime.begin({"id": "write", "kind": "compute", "writes": ["A"]})
        self.assertNotIn("A", runtime.caches["cache.llc"].entries)

    def test_pending_fill_cannot_restore_invalidated_data(self):
        from archsearch.models.cache.runtime import CacheRuntime

        document = plan(*example())
        document["cache_models"]["cache.llc"] = "lru"
        runtime = CacheRuntime(document)
        read = document["tasks"][0]
        runtime.begin(read)
        runtime.begin({"id": "write", "kind": "compute", "writes": ["A"]})
        runtime.complete(read)
        self.assertNotIn("A", runtime.caches["cache.llc"].entries)
