import unittest
from copy import deepcopy

from archsearch.simulation.engine import simulate
from tests.helpers import example, plan


class CacheBandwidthTests(unittest.TestCase):
    def test_read_hit_write_through_then_read_miss(self):
        for mode in ("static", "dynamic", "tile", "transaction"):
            with self.subTest(mode=mode):
                a, w, m = example()
                for component in a["components"]:
                    if component["type"] in ("cache", "buffer_cache"):
                        component["replacement_policy"] = "lru"
                pool = a["components"][2]["ports"]["memory_bus"]
                pool["policy"] = mode if mode in ("static", "dynamic") else "token_bucket"
                pool["parameters"] = {
                    "units": {link: "cu0" for link in pool["links"]},
                }
                if mode in ("tile", "transaction"):
                    pool["parameters"].update(mode=mode, burst_bytes=4096)
                if mode == "transaction":
                    pool["parameters"].update(
                        cache_line_bytes=128,
                        transaction_bytes=128,
                        max_outstanding=4,
                        response_latency_seconds=1e-8,
                    )
                read = deepcopy(w["tasks"][0])
                read.update(mode="sync")
                hit = dict(read, id="hit", depends=["load_A"])
                write = {
                    "id": "write",
                    "kind": "transfer",
                    "stream": "main",
                    "depends": ["hit"],
                    "src": "stageA",
                    "dst": "A",
                    "mode": "sync",
                }
                again = dict(read, id="again", depends=["write"])
                w["tasks"] = [read, hit, write, again]
                m["bindings"] = {
                    "load_A": {"route": "load"},
                    "hit": {"route": "load"},
                    "write": {"route": "store"},
                    "again": {"route": "load"},
                }
                result = simulate(plan(a, w, m))
                self.assertEqual(result["caches"]["storage.local.cache"]["hits"], 1)
                self.assertEqual(result["caches"]["storage.local.cache"]["misses"], 2)
                self.assertEqual(result["resources"]["link:link.memory_llc:shared"]["bytes"], 8192)
                self.assertEqual(result["resources"]["link:link.store:shared"]["bytes"], 4096)
                if mode == "transaction":
                    self.assertEqual(result["transaction_controllers"]["memory.main:memory_bus"]["issued"], 96)
                self.assertEqual(result, simulate(plan(a, w, m)))
