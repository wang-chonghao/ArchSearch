import unittest

from archsearch.models.transfer.bandwidth import validate_model
from archsearch.simulation.engine import simulate
from tests.unit.test_transfer_models import document


def transaction_document():
    doc = document("token_bucket", (256, 128))
    spec = doc["bandwidth_models"]["p"]
    spec["model"].update(
        mode="transaction",
        burst_bytes=256,
        transaction_bytes=128,
        cache_line_bytes=128,
        max_outstanding=2,
        response_latency_seconds=10,
    )
    spec["bandwidth"].update(read=64, write=64, total=64)
    for task in doc["tasks"]:
        task["potential_constraints"][0]["bandwidth"].update(read=128, write=128, total=128)
    return doc


class TransactionTokenTests(unittest.TestCase):
    def test_slots_hold_until_response_and_round_robin(self):
        result = simulate(transaction_document())
        self.assertAlmostEqual(result["seconds"], 22)
        stats = result["transaction_controllers"]["p"]
        self.assertEqual(stats["issued"], 3)
        self.assertEqual(stats["peak_outstanding"], 2)
        self.assertEqual(stats["outstanding"], 0)
        admitted = [e for e in result["trace"] if e["id"].endswith(":admit")]
        self.assertEqual([e["task"] for e in admitted], ["t0", "t1", "t0"])
        self.assertEqual([e["start"] for e in admitted], [0, 0, 11])

    def test_empty_tokens_delay_admission(self):
        doc = transaction_document()
        doc["bandwidth_models"]["p"]["model"]["initial_tokens_bytes"] = 0
        result = simulate(doc)
        admitted = [e for e in result["trace"] if e["id"].endswith(":admit")]
        self.assertEqual(admitted[0]["start"], 2)
        self.assertEqual(admitted[1]["start"], 4)

    def test_partial_tile_full_line_charge(self):
        doc = transaction_document()
        doc["tasks"] = doc["tasks"][:1]
        doc["tasks"][0]["bytes"] = 129
        result = simulate(doc)
        self.assertEqual(result["transaction_controllers"]["p"]["issued"], 2)
        self.assertAlmostEqual(result["seconds"], 12)
        self.assertEqual(result, simulate(doc))

    def test_missing_parameters_and_small_bucket_rejected(self):
        original = transaction_document()["bandwidth_models"]["p"]["model"]
        for field in ("transaction_bytes", "cache_line_bytes", "max_outstanding", "response_latency_seconds"):
            spec = dict(original)
            del spec[field]
            with self.assertRaises(ValueError):
                validate_model(spec, list(spec["units"]))
        spec = dict(original, burst_bytes=64)
        with self.assertRaises(ValueError):
            validate_model(spec, list(spec["units"]))
