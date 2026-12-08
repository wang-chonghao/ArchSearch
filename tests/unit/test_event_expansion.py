"""Exact event scheduling equivalence across expansion and reclamation modes."""

import unittest

from archsearch.components.models import Compute, Storage
from archsearch.simulation.bandwidth_engine import simulate_bandwidth
from archsearch.simulation.report import normalize_report
from archsearch.workload import Program
from tests.unit.test_dispatch import EXAMPLE, eager_plan
from tests.unit.test_transaction_tokens import transaction_document


def run_mode(plan, mode="ready", reclaim=True):
    runtime = {**plan, "tasks": []} if "task_templates" in plan else plan
    result = simulate_bandwidth(runtime, event_mode=mode, reclaim=reclaim, diagnostics=True)
    stats = result.pop("event_storage")
    return normalize_report(result, runtime), stats


class EventExpansionTests(unittest.TestCase):
    def assert_modes(self, plan):
        expected, old_stats = run_mode(plan, "eager", False)
        for mode, reclaim in (("eager", True), ("ready", False), ("ready", True)):
            actual, stats = run_mode(plan, mode, reclaim)
            self.assertEqual(actual, expected)
            self.assertEqual(stats["created"], stats["completed"])
            self.assertEqual(stats["deferred_operations"], 0)
            if reclaim:
                self.assertEqual(stats["final_live_nodes"], 0)
        return old_stats, run_mode(plan)[1]

    def test_long_reduction_and_reclamation(self):
        a, m = EXAMPLE["setup"](1)
        m["parameters"] = {"M": 16, "N": 16, "K": 2048}
        c = EXAMPLE["make_workload"]().compile(a, m)
        old, new = self.assert_modes(c.plan)
        self.assertLess(new["peak_live_nodes"], old["peak_live_nodes"] / 2)

    def test_shared_cache_dynamic_dispatch_and_unused_candidates(self):
        a, m = EXAMPLE["setup"](2, cached=True, slow_first=True)
        c = EXAMPLE["make_workload"]().compile(a, m)
        self.assert_modes(c.plan)
        self.assert_modes(eager_plan(c.plan))

    def test_transaction_outstanding_and_zero_tokens(self):
        for tokens in (0, 256):
            plan = transaction_document()
            plan["bandwidth_models"]["p"]["model"]["initial_tokens_bytes"] = tokens
            self.assert_modes(plan)

    def test_ping_pong_reuse_preserves_prefetch(self):
        a, m = EXAMPLE["setup"](1)
        p = Program("ping_pong")
        external = p.role("external", Storage, kind="memory")
        local = p.role("local", Storage, kind="buffer")
        unit = p.role("tensor", Compute)
        load = p.route("load", external, local, access="read")
        p.route("store", local, external, access="write")
        src = p.tensor("src", (128,), "fp16", external, initialized=True)
        buf = p.tensor("slots", (2, 16), "fp16", local)
        out = p.tensor("out", (16,), "fp16", local)
        with p.task("output_tiles", grid=(1,)):
            with p.loop("k", 8) as k:
                p.copy(src[k * 16 : (k + 1) * 16], buf[k % 2, :], route=load, stream="load")
                p.compute(
                    unit,
                    "matmul.fp16",
                    reads=[buf[k % 2, :]],
                    writes=[out],
                    work=10000,
                    work_unit="FLOP",
                    stream="compute",
                )
        c = p.compile(a, m)
        self.assert_modes(c.plan)
        result, _ = run_mode(c.plan)
        trace = {e["id"]: e for e in result["trace"]}
        self.assertLess(trace["g0.cu0.t2:submit"]["start"], trace["g0.cu0.t1:compute"]["end"])
        self.assertGreaterEqual(trace["g0.cu0.t4:submit"]["start"], trace["g0.cu0.t1:compute"]["end"])
