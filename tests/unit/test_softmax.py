import runpy
import unittest
from archsearch.architecture.model import Architecture
from archsearch.components.models import Compute
from archsearch.workload import Program
from tests.helpers import ROOT

SOFTMAX = runpy.run_path(str(ROOT / "workloads/softmax.py"))


def assert_exclusive(test, result):
    spans = {}
    for event in result["trace"]:
        if event["end"] <= event["start"]:
            continue
        for resource in event["resources"]:
            if resource.startswith("compute:"):
                spans.setdefault(resource, []).append((event["start"], event["end"]))
    test.assertTrue(spans)
    for resource, intervals in spans.items():
        intervals.sort()
        for before, after in zip(intervals, intervals[1:]):
            test.assertLessEqual(before[1], after[0]+1e-18, resource)


class ComputeExclusivityTests(unittest.TestCase):
    def test_same_cube_serializes_across_operations_and_streams(self):
        for fluid in (False, True):
            for separate in (False, True):
                with self.subTest(fluid=fluid, separate=separate):
                    bw = dict(read=1e9, write=1e9, shared=True, total=1e9)
                    components = [dict(id=name, type="compute", operations={op: dict(rate=1e6, unit="FLOP/s")
                        for op in ("matmul.fp16", "matmul.fp32")}) for name in ("cube0", "cube1")]
                    components += [dict(id=name, type="buffer", capacity_bytes=1024, bandwidth=bw) for name in ("a", "b")]
                    components.append(dict(id="link", type="interconnect", src="a", dst="b", bandwidth=bw, latency_seconds=0))
                    pools = [dict(id="bus", links=["link"], bandwidth=bw,
                                  model=dict(kind="dynamic", units={"link": "u"}))] if fluid else []
                    arch = Architecture.from_dict(dict(schema="archsearch.architecture.v1", id="exclusive",
                        components=components, compute_access={"cube0": [], "cube1": []}, shared_bandwidth=pools))
                    p = Program("independent")
                    first, second = p.role("first", Compute), p.role("second", Compute)
                    p.compute(first, "matmul.fp16", work=100, work_unit="FLOP", stream="one")
                    p.compute(second, "matmul.fp32", work=200, work_unit="FLOP", stream="two")
                    result = p.compile(arch, dict(roles={"first": "cube0", "second": "cube1" if separate else "cube0"}, routes={})).run()
                    self.assertAlmostEqual(result["seconds"], 200e-6 if separate else 300e-6, delta=1e-15)
                    assert_exclusive(self, result)

    def test_softmax_scaling_work_and_exclusivity(self):
        for mode in ("static", "dynamic"):
            for count in (1, 2, 4):
                arch, mapping = SOFTMAX["setup"](count, mode)
                result = SOFTMAX["make_workload"]().compile(arch, mapping).run()
                # Each wave: count us load + five 1 us compute stages + count us store.
                self.assertAlmostEqual(result["seconds"], (4/count)*(5+2*count)*1e-6, delta=1e-15)
                self.assertEqual(result["work"]["element_op"], 4*(2*255+3*256))
                self.assertEqual(result["resources"]["shared_link:bus:shared"]["bytes"], 8192)
                assert_exclusive(self, result)

    def test_softmax_independent_rate_sensitivity(self):
        for sfu, bandwidth, expected in [(1, 1, 7), (2, 1, 6.5), (1, .5, 9)]:
            arch, mapping = SOFTMAX["setup"](sfu_scale=sfu, bandwidth_scale=bandwidth)
            result = SOFTMAX["make_workload"](rows=1).compile(arch, mapping).run()
            self.assertAlmostEqual(result["seconds"], expected*1e-6, delta=1e-15)
