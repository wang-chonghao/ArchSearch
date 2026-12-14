import json
import unittest

from archsearch.architecture.model import Architecture
from archsearch.components.models import Compute, Storage
from archsearch.simulation.engine import simulate
from archsearch.workload import Program


def example(capacity=128, same_fu=False, limit=None, mode="dynamic", separate=False):
    program = Program("registers")
    roles = {}
    components = []
    access = {}
    for register in (["r0", "r1"] if separate else ["r0"]):
        components.append(dict(id=register, type="register", capacity_bytes=capacity,
                               allocation_granularity_bytes=64))
    for i in range(2):
        role = program.role(f"reg{i}", Storage, kind="register")
        fu = program.role(f"op{i}", Compute)
        data = program.tensor(f"x{i}", (9,), "fp32", role, initialized=True)
        roles[role.name] = f"r{i}" if separate else "r0"
        roles[fu.name] = "fu0" if same_fu else f"fu{i}"
        if roles[fu.name] not in access:
            components.append(dict(id=roles[fu.name], type="compute",
                                   operations={"add.fp32": dict(rate=1e6, unit="element_op/s")}))
            access[roles[fu.name]] = ["r0", "r1"] if separate else ["r0"]
        with program.task(f"tile{i}", grid=(1,)):
            program.compute(fu, "add.fp32", reads=[data], work=10)
    group = dict(template="CU", parent=None, members=[c["id"] for c in components])
    if limit is not None:
        group["max_resident_tasks"] = limit
    arch = Architecture.from_dict(dict(schema="archsearch.architecture.v1", id="register_test",
                                       components=components, compute_access=access, groups={"cu": group}))
    dispatch = dict(mode=mode, units={"unit": dict(roles=roles)},
                    tasks={f"tile{i}": dict(candidates=["unit"]) for i in range(2)})
    return program.compile(arch, dict(dispatch=dispatch))


class ResidencyTests(unittest.TestCase):
    def test_register_granularity_and_release(self):
        for mode in ("static", "dynamic"):
            limited = example(127, mode=mode).run()
            self.assertAlmostEqual(limited["seconds"], 20e-6, delta=1e-15)
            self.assertEqual(limited["residency"]["peak_bytes"]["r0"], 64)
            self.assertEqual(limited["residency"]["capacity_blocked_tasks"], 1)
            a, b = limited["dispatches"]
            self.assertEqual(a["end"], b["start"])
            compiled = example(mode=mode)
            result = compiled.run()
            self.assertAlmostEqual(result["seconds"], 10e-6, delta=1e-15)
            self.assertEqual(result["residency"]["peak_bytes"]["r0"], 128)
            self.assertEqual(result, simulate(json.loads(json.dumps(compiled.plan))))
            self.assertEqual(compiled.run(retain_trace=False)["residency"], result["residency"])

    def test_independent_files_and_shared_fu(self):
        split = example(64, separate=True).run()
        self.assertEqual(split["residency"]["peak_bytes"], {"r0": 64, "r1": 64})
        self.assertAlmostEqual(split["seconds"], 10e-6, delta=1e-15)
        shared = example(same_fu=True).run()
        self.assertEqual(shared["residency"]["peak_tasks_by_unit"]["unit"], 2)
        self.assertAlmostEqual(shared["seconds"], 20e-6, delta=1e-15)

    def test_limit_and_invalid_config(self):
        self.assertAlmostEqual(example(limit=1).run()["seconds"], 20e-6, delta=1e-15)
        for limit in (0, -1, True, 1.5):
            with self.assertRaises(ValueError):
                example(limit=limit)


    def test_softmax_overlap_and_fixed_global_allocation(self):
        from tests.unit.test_softmax import SOFTMAX, assert_exclusive
        for limit, peak, duration in [(1, 1, 28), (2, 2, 17), (None, 4, 14)]:
            arch, mapping = SOFTMAX["setup"](max_resident_tasks=limit)
            result = SOFTMAX["make_workload"]().compile(arch, mapping).run()
            self.assertAlmostEqual(result["seconds"], duration * 1e-6, delta=1e-15)
            self.assertEqual(result["residency"]["peak_bytes"], {"dram": 8192, "cu0.local": peak * 1032})
            assert_exclusive(self, result)
