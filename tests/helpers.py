import json
from pathlib import Path

from archsearch.architecture.model import Architecture
from archsearch.dsl.model import Workload
from archsearch.mapping import build_plan

ROOT = Path(__file__).resolve().parents[1]


def example():
    return [
        json.loads((ROOT / path).read_text(encoding="utf-8"))
        for path in (
            "architectures/synthetic.json",
            "workloads/async_vector.json",
            "mappings/async_vector.json",
        )
    ]


def plan(a, w, m):
    return build_plan(Architecture.from_dict(a), Workload.from_dict(w), m)
