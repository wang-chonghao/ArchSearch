import json
import random
import unittest
from itertools import product
from archsearch.workload import Program
from archsearch.components.models import Storage, Compute
from archsearch.workload.regions import RegionFrontier, subtract, intersection
from archsearch.simulation.engine import simulate
from archsearch.models.cache.runtime import CacheRuntime
from tests.unit.test_workload_dsl import EXAMPLE as FIXED
from tests.unit.test_dispatch import EXAMPLE as MULTI


class RegionDependencyTests(unittest.TestCase):
    def test_randomized_frontier_matches_element_reference(self):
        rng = random.Random(183)
        for rank in (1, 2, 3):
            frontier = RegionFrontier()
            cells = {}
            for event in range(180):
                box = tuple((a := rng.randrange(5), rng.randrange(a + 1, 7)) for _ in range(rank))
                points = list(product(*(range(a, b) for a, b in box)))
                write = rng.choice((True, False))
                initialized = False
                invalid = not write and any(p not in cells or not cells[p][2] for p in points)
                if invalid:
                    with self.assertRaisesRegex(ValueError, "uninitialized"):
                        frontier.access("x", box, event)
                    continue
                expected = set()
                for point in points:
                    writer, readers, valid = cells.get(point, (None, set(), False))
                    if writer is not None:
                        expected.add(writer)
                    if write:
                        expected.update(readers)
                self.assertEqual(frontier.access("x", box, event, write=write), expected)
                for point in points:
                    writer, readers, valid = cells.get(point, (None, set(), False))
                    cells[point] = (event, set(), True) if write else (writer, readers | {event}, valid)

    def setup_program(self, initialized=False):
        p = Program("regions")
        mem = p.role("mem", Storage, kind="memory")
        buf = p.role("buf", Storage, kind="buffer")
        comp = p.role("comp", Compute)
        load = p.route("load", mem, buf)
        x = p.tensor("x", (128,), "fp32", mem, initialized=True)
        y = p.tensor("y", (128,), "fp32", buf, initialized=initialized)
        m = dict(roles={"mem": "dram", "buf": "scratch", "comp": "matrix"}, routes={"load": ["load_link"]})
        return p, x, y, comp, load, m

    def test_whole_load_split_compute_and_exact_capacity(self):
        p, x, y, u, load, m = self.setup_program()
        p.copy(x, y, route=load)
        p.compute(u, "matmul.fp16", reads=[y[:64]], work=64, work_unit="FLOP", stream="a")
        p.compute(u, "matmul.fp16", reads=[y[64:]], work=64, work_unit="FLOP", stream="b")
        c = p.compile(FIXED["make_architecture"](), m)
        self.assertEqual(c.plan["reserved_bytes"]["scratch"], 512)
        self.assertEqual(c.plan["tasks"][1]["completion_dependencies"], ["t0"])
        self.assertEqual(c.plan["tasks"][2]["completion_dependencies"], ["t0"])
        r = c.run()
        self.assertEqual(r["work"], {"FLOP": 128})
        self.assertEqual(r["resources"]["link:load_link:shared"]["bytes"], 512)
        self.assertEqual(r, simulate(json.loads(json.dumps(c.plan))))

    def test_combined_writes_initialize_read_but_gap_rejected(self):
        for stop in (64, 63):
            p, x, y, u, load, m = self.setup_program()
            p.copy(x[:stop], y[:stop], route=load, stream="a")
            p.copy(x[64:], y[64:], route=load, stream="b")
            p.compute(u, "matmul.fp16", reads=[y], work=128, work_unit="FLOP")
            if stop == 63:
                with self.assertRaisesRegex(ValueError, "uninitialized"):
                    p.compile(FIXED["make_architecture"](), m)
            else:
                c = p.compile(FIXED["make_architecture"](), m)
                self.assertEqual(set(c.plan["tasks"][2]["completion_dependencies"]), {"t0", "t1"})

    def test_partial_overwrite_preserves_unwritten_reader_and_writer(self):
        p, x, y, u, load, m = self.setup_program()
        p.copy(x, y, route=load)
        p.compute(u, "matmul.fp16", reads=[y], work=1, work_unit="FLOP", stream="reader")
        p.compute(u, "matmul.fp16", writes=[y[:64]], work=1, work_unit="FLOP", stream="w0")
        p.compute(u, "matmul.fp16", writes=[y[64:]], work=1, work_unit="FLOP", stream="w1")
        p.compute(u, "matmul.fp16", reads=[y], work=1, work_unit="FLOP", stream="consumer")
        c = p.compile(FIXED["make_architecture"](), m)
        self.assertEqual(set(c.plan["tasks"][3]["completion_dependencies"]), {"t0", "t1"})
        self.assertEqual(set(c.plan["tasks"][4]["completion_dependencies"]), {"t2", "t3"})

    def dispatch_program(self, gap=False, internal=False):
        p = Program("shared_regions")
        ext = p.role("external", Storage, kind="memory")
        loc = p.role("local", Storage, kind="buffer")
        u = p.role("tensor", Compute)
        load = p.route("load", ext, loc)
        store = p.route("store", loc, ext, access="write")
        x = p.tensor("x", (128,), "fp32", ext)
        y = p.tensor("y", (128,), "fp32", loc, initialized=True)
        with p.task("producer", grid=(1,)):
            p.copy(y[: 63 if gap else 64], x[: 63 if gap else 64], route=store)
            p.copy(y[64:], x[64:], route=store)
            if internal:
                p.copy(x, y, route=load)
        with p.task("consumer", grid=(1,)):
            p.copy(x, y, route=load)
        a, m = MULTI["setup"](2, cached=True)
        m["dispatch"]["tasks"] = {"producer": dict(candidates=["cu0"]), "consumer": dict(candidates=["cu1"])}
        return p, a, m

    def test_dispatch_union_coverage_and_internal_production(self):
        for internal in (False, True):
            p, a, m = self.dispatch_program(internal=internal)
            c = p.compile(a, m)
            self.assertEqual(c.plan["dispatch"]["groups"][1]["depends"], ["producer[0]"])
            r = c.run()
            self.assertGreaterEqual(r["dispatches"][1]["start"], r["dispatches"][0]["end"])
            self.assertEqual(r, simulate(json.loads(json.dumps(c.plan))))
            m["dispatch"]["mode"] = "static"
            self.assertEqual(p.compile(a, m).run()["seconds"], r["seconds"])
        p, a, m = self.dispatch_program(gap=True)
        with self.assertRaisesRegex(ValueError, "uninitialized global"):
            p.compile(a, m)

    def test_cache_overlap_invalidates_resident_and_inflight_fills(self):
        regions = {
            "whole": dict(tensor="x", bounds=[[0, 128]]),
            "part": dict(tensor="x", bounds=[[32, 64]]),
            "other": dict(tensor="x", bounds=[[128, 160]]),
        }
        cache = CacheRuntime(
            dict(cache_models={"c": "lru"}, selected_capacities={"c": 4096}, data_regions=regions)
        )

        def read(key, identity):
            return dict(
                id=key,
                kind="transfer",
                access="read",
                reads=[identity],
                writes=[],
                potential_path=["mem", "c", "buf"],
                bytes=512,
            )

        full = read("r0", "whole")
        cache.begin(full)
        cache.complete(full)
        self.assertEqual(cache.begin(read("r1", "whole")), 1)
        write = dict(id="w", kind="compute", reads=[], writes=["part"])
        cache.begin(write)
        cache.complete(write)
        self.assertEqual(cache.begin(read("r2", "whole")), 0)
        # r1 started before the overlapping write: its completion must not refill stale data.
        cache.complete(read("r1", "whole"))
        self.assertEqual(cache.begin(read("r3", "whole")), 0)
        cache.complete(read("r2", "whole"))
        cache.begin(dict(id="w2", kind="compute", reads=[], writes=["other"]))
        self.assertEqual(cache.begin(read("r4", "whole")), 1)

    def test_relocated_partial_producers_cover_full_consumer(self):
        from unittest.mock import patch

        p = Program("relocated_regions")
        ext = p.role("external", Storage, kind="memory")
        loc = p.role("local", Storage, kind="buffer")
        p.role("tensor", Compute)
        load = p.route("load", ext, loc)
        store = p.route("store", loc, ext, access="write")
        x = p.tensor("x", (128,), "fp32", ext)
        y = p.tensor("y", (128,), "fp32", loc, initialized=True)
        with p.task("producer", grid=(4,)) as (i,):
            p.copy(y[:32], x[i * 32 : (i + 1) * 32], route=store)
        with p.task("consumer", grid=(1,)):
            p.copy(x, y, route=load)
        a, m = MULTI["setup"](2, cached=True)
        m["dispatch"]["tasks"] = {name: dict(candidates=["cu0", "cu1"]) for name in ("producer", "consumer")}
        c = p.compile(a, m)
        self.assertEqual(
            set(c.plan["dispatch"]["groups"][-1]["depends"]), {f"producer[{i}]" for i in range(4)}
        )
        result = c.run()
        with patch("archsearch.workload.dispatch.translation_model", return_value=None):
            self.assertEqual(result, p.compile(a, m).run())
        self.assertEqual(result, simulate(json.loads(json.dumps(c.plan))))

    def test_different_offset_partial_waw_and_multidimensional_holes(self):
        f = RegionFrontier()
        self.assertEqual(f.access("x", ((0, 4), (0, 4)), "a", write=True), set())
        self.assertEqual(f.access("x", ((2, 6), (2, 6)), "b", write=True), {"a"})
        self.assertEqual(f.access("x", ((0, 4), (0, 4)), "c"), {"a", "b"})
        with self.assertRaisesRegex(ValueError, "uninitialized"):
            f.access("x", ((0, 6), (0, 6)), "d")

    def test_cache_subregion_write_forces_full_reload_in_simulation(self):
        p = Program("cache_aliases")
        ext = p.role("external", Storage, kind="memory")
        loc = p.role("local", Storage, kind="buffer")
        p.role("tensor", Compute)
        load = p.route("load", ext, loc)
        store = p.route("store", loc, ext, access="write")
        x = p.tensor("x", (128,), "fp32", ext, initialized=True)
        y = p.tensor("y", (128,), "fp32", loc)
        with p.task("output_tiles", grid=(1,)):
            p.copy(x, y, route=load)
            p.copy(y[32:64], x[32:64], route=store)
            p.copy(x, y, route=load)
        a, m = MULTI["setup"](1, cached=True)
        result = p.compile(a, m).run()
        self.assertEqual(result["caches"]["llc"]["hits"], 0)
        self.assertEqual(result["resources"]["link:dram_llc:shared"]["bytes"], 1024)
