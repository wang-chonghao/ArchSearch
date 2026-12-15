import unittest

from archsearch.models.transfer.bandwidth import TokenBucket, fair_rates
from archsearch.simulation.engine import simulate
from tests.helpers import example, plan


def document(kind, sizes=(50, 150)):
    bw = {"read": 100, "write": 100, "shared": True, "total": 100}
    model = {"kind": kind, "units": {"l0": "cu0", "l1": "cu1"}}
    if kind == "token_bucket":
        model["burst_bytes"] = 100
    tasks = []
    for index, size in enumerate(sizes):
        link = "l" + str(index)
        tasks.append(
            {
                "id": "t" + str(index),
                "kind": "transfer",
                "stream": str(index),
                "reads": ["a"],
                "writes": ["b" + str(index)],
                "completion_dependencies": [],
                "submit_after": None,
                "links": [link],
                "potential_path": ["mem", "buf"],
                "bytes": size,
                "access": "read",
                "link_latency_seconds": {link: 0},
                "potential_constraints": [
                    {"resource": "link:" + link, "bandwidth": {**bw, "read": 10000, "total": 10000}},
                    {"resource": "shared_link:p", "bandwidth": bw, "links": [link]},
                ],
            }
        )
    return {
        "architecture": "a",
        "workload": "w",
        "tasks": tasks,
        "cache_models": {},
        "reserved_bytes": {},
        "selected_capacities": {},
        "bandwidth_models": {"p": {"model": model, "bandwidth": bw, "active_units": None}},
    }


class TransferModelTests(unittest.TestCase):
    def test_static_does_not_redistribute(self):
        self.assertAlmostEqual(simulate(document("static"))["seconds"], 3)

    def test_dynamic_reallocates_on_completion(self):
        result = simulate(document("dynamic"))
        self.assertAlmostEqual(result["seconds"], 2)
        self.assertEqual(len(result["bandwidth_allocations"]), 2)

    def test_fair_by_unit_not_request(self):
        self.assertEqual(fair_rates(100, {"a": "u", "b": "u", "c": "v"}), {"a": 25, "b": 25, "c": 50})

    def test_idle_enabled_units_keep_share(self):
        doc = document("static", (100,))
        self.assertAlmostEqual(simulate(doc)["seconds"], 2)
        doc["bandwidth_models"]["p"]["active_units"] = ["cu0"]
        self.assertAlmostEqual(simulate(doc)["seconds"], 1)
        doc = document("dynamic", (100,))
        self.assertAlmostEqual(simulate(doc)["seconds"], 1)

    def test_tokens_burst_refill_and_large_tile(self):
        bucket = TokenBucket(100, 100, 100)
        self.assertEqual(bucket.reserve(0, 100), 0)
        self.assertEqual(bucket.reserve(0, 200), 2)
        self.assertEqual(bucket.reserve(4, 100), 4)
        self.assertAlmostEqual(simulate(document("token_bucket", (100, 100)))["seconds"], 1.01)

    def test_architecture_and_mapping(self):
        a, w, m = example()
        pool = a["components"][2]["ports"]["memory_bus"]
        pool.update(policy="dynamic", parameters=dict(units={link: "cu0" for link in pool["links"]}))
        result = simulate(plan(a, w, m))
        self.assertEqual(result["status"], "simulated")

    def test_dynamic_arrival_changes_existing_rate(self):
        doc = document("dynamic", (100, 100))
        delay = {
            "id": "delay",
            "kind": "compute",
            "reads": [],
            "writes": [],
            "completion_dependencies": [],
            "submit_after": None,
            "execution_resource": "compute:timer",
            "exclusive_service_seconds": 0.5,
        }
        doc["tasks"].insert(0, delay)
        doc["tasks"][2]["completion_dependencies"] = ["delay"]
        result = simulate(doc)
        self.assertAlmostEqual(result["seconds"], 2)
        intervals = result["bandwidth_allocations"]
        self.assertEqual(intervals[0]["rates"], {"t0:hop:0": 100})
        self.assertEqual(intervals[1]["rates"], {"t0:hop:0": 50, "t1:hop:0": 50})

    def test_shared_read_write_budget(self):
        doc = document("dynamic", (100, 100))
        doc["tasks"][1]["access"] = "write"
        self.assertAlmostEqual(simulate(doc)["seconds"], 2)

    def test_unknown_and_inactive_units_rejected(self):
        for selected in (["unknown"], ["cu0"]):
            doc = document("static")
            doc["bandwidth_models"]["p"]["active_units"] = selected
            with self.assertRaises(ValueError):
                simulate(doc)
