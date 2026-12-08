import json, math, random, unittest
from copy import deepcopy
from unittest.mock import patch
from archsearch.workload.packed import PackedRows, rows
from archsearch.workload.regions import RegionIndex
from archsearch.simulation.engine import simulate
from archsearch.simulation.timeline import timeline_html
from tests.unit.test_dispatch import EXAMPLE
from tests.unit.test_workload_dsl import EXAMPLE as FIXED


class CompactWorkloadTests(unittest.TestCase):
    def test_lossless_templates_and_independent_public_rows(self):
        rng = random.Random(13)
        original = [
            dict(
                id=f"t{i}",
                nested={"indices": [i, i * 3], "constant": ["same"]},
                value=rng.choice([0.0, -0.0, 0.1, 1e100]),
                flag=i % 2 == 0,
            )
            for i in range(250)
        ]
        packed = PackedRows()
        for row in original:
            packed.append(row)
        packed.freeze()
        for candidate in (packed, deepcopy(packed), rows(json.loads(json.dumps(packed)))):
            self.assertEqual(list(candidate), original)
            self.assertEqual([candidate.readonly(i) for i in range(len(candidate))], original)
            for i in range(len(candidate)):
                self.assertEqual(candidate[i]["value"].hex(), original[i]["value"].hex())
            candidate[0]["nested"]["constant"].append("changed")
            self.assertEqual(candidate[0], original[0])
            self.assertEqual(candidate[-1], original[-1])
            with self.assertRaises(IndexError):
                candidate[len(candidate)]
        self.assertEqual(list(rows(json.loads(json.dumps(PackedRows().freeze())))), [])

    def test_region_index_matches_pairwise_reference(self):
        rng = random.Random(77)
        index, accepted = RegionIndex(), []
        for _ in range(500):
            starts = [rng.randrange(40), rng.randrange(40)]
            box = tuple((v, v + rng.randrange(1, 8)) for v in starts)
            conflict = box not in accepted and any(
                all(a < d and c < b for (a, b), (c, d) in zip(box, old)) for old in accepted
            )
            if conflict:
                with self.assertRaisesRegex(ValueError, "overlapping"):
                    index.add("tensor", box)
            else:
                index.add("tensor", box)
                if box not in accepted:
                    accepted.append(box)

    def test_relocation_matches_full_compile_and_json_reload(self):
        a, m = EXAMPLE["setup"](2, cached=True, slow_first=True)
        p = EXAMPLE["make_workload"]()
        compact = p.compile(a, m)
        with patch("archsearch.workload.dispatch.translation_model", return_value=None):
            reference = p.compile(a, m)
        result = compact.run()
        self.assertEqual(result, reference.run())
        self.assertEqual(result, simulate(json.loads(json.dumps(compact.plan))))
        self.assertEqual(result, compact.run())

    def test_tile_dependent_work_falls_back(self):
        from archsearch.workload import Program
        from archsearch.components.models import Compute

        a, m = EXAMPLE["setup"](2)
        p = Program("variable_work")
        unit = p.role("tensor", Compute)
        with p.task("output_tiles", grid=(4,)) as (i,):
            p.compute(unit, "matmul.fp16", work=(i + 1) * 100, work_unit="FLOP")
        m["roles"] = {}
        m["routes"] = {}
        for config in m["dispatch"]["units"].values():
            config["roles"] = {"tensor": config["roles"]["tensor"]}
            config["routes"] = {}
        result = p.compile(a, m).run()
        self.assertEqual(result["work"], {"FLOP": 1000})

    def test_exclusive_frontier_matches_legacy_full_report(self):
        c = FIXED["make_workload"]().compile(FIXED["make_architecture"](), FIXED["make_mapping"]())
        legacy = {**c.plan, "tasks": list(c.plan["tasks"])}
        self.assertEqual(c.run(), simulate(legacy))
        self.assertEqual(c.run(), simulate(json.loads(json.dumps(c.plan))))
        self.check_summary(c.run(), simulate(legacy, retain_trace=False))

    def check_summary(self, full, summary):
        for key in ("seconds", "work", "caches", "reserved_bytes", "transaction_controllers"):
            self.assertEqual(full[key], summary[key], key)
        self.assertEqual(full["resources"].keys(), summary["resources"].keys())
        for key, values in full["resources"].items():
            for metric, value in values.items():
                self.assertTrue(
                    math.isclose(value, summary["resources"][key][metric], rel_tol=1e-12, abs_tol=1e-20),
                    (key, metric),
                )
        self.assertEqual(summary["trace"], [])
        self.assertEqual(summary["tasks"], {})
        self.assertEqual(summary["bandwidth_allocations"], [])
        with self.assertRaisesRegex(ValueError, "retain_trace"):
            timeline_html(summary)

    def test_summary_preserves_predictions(self):
        for cached in (False, True):
            a, m = EXAMPLE["setup"](2, cached=cached, slow_first=True)
            c = EXAMPLE["make_workload"]().compile(a, m)
            self.check_summary(c.run(), c.run(retain_trace=False))
        c = FIXED["make_workload"]().compile(FIXED["make_architecture"](), FIXED["make_mapping"]())
        self.check_summary(c.run(), c.run(retain_trace=False))

    def test_relocation_checks_later_tile_bounds(self):
        a, m = EXAMPLE["setup"](2)
        p = EXAMPLE["make_workload"]()
        # Grid extends beyond declared M only in a later tile.
        p.body[0].extents = (5, 2)
        with self.assertRaisesRegex(ValueError, "bounds"):
            p.compile(a, m)

    def test_changed_relative_aliases_disable_relocation(self):
        from archsearch.workload import Program
        from archsearch.components.models import Storage, Compute
        from archsearch.workload.relocation import translation_model

        p = Program("aliases")
        storage = p.role("local", Storage, kind="buffer")
        unit = p.role("tensor", Compute)
        tensor = p.tensor("data", (64,), "fp16", storage, initialized=True)
        with p.task("tiles", grid=(2,)) as (i,):
            p.compute(unit, "matmul.fp16", reads=[tensor[i * 16 : (i + 1) * 16]], work=1, work_unit="FLOP")
            p.compute(unit, "matmul.fp16", reads=[tensor[:16]], work=1, work_unit="FLOP")
        self.assertIsNone(translation_model(p, p.body[0], {}))

    def test_report_context_cannot_mutate_shared_templates(self):
        a, m = EXAMPLE["setup"](2)
        c = EXAMPLE["make_workload"]().compile(a, m)
        expected = c.run()
        edited = c.run()
        for task in edited["tasks"].values():
            for context in task.get("source_context", []):
                context["indices"].append(999)
        self.assertEqual(expected, c.run())

    def test_ordered_validation_matches_general_validator(self):
        from archsearch.dsl.model import Workload
        from archsearch.workload.ordered import ordered_workload

        c = FIXED["make_workload"]().compile(FIXED["make_architecture"](), FIXED["make_mapping"]())
        raw = {**c.workload, "tasks": list(c.workload["tasks"])}
        general = Workload.from_dict(raw)
        compact = ordered_workload(c.workload)
        self.assertEqual(dict(general.tasks), dict(compact.tasks))
        self.assertEqual(dict(general.data), dict(compact.data))
