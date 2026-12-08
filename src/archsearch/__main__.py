"""Validate architecture, workload, and mapping; emit a bound execution plan."""

import argparse
import hashlib
import json
from pathlib import Path

from archsearch.architecture.model import Architecture
from archsearch.dsl.model import Workload
from archsearch.io import read_json
from archsearch.generator import generate
from archsearch.components.models import component_catalog
from archsearch.mapping import build_plan


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    validate = commands.add_parser("validate", help="validate architecture, workload and mapping")
    for name in ("architecture", "workload", "mapping"):
        validate.add_argument("--" + name, type=Path, required=True)
    validate.add_argument("--output", type=Path)
    build = commands.add_parser("generate", help="generate an architecture instance from ArchDSL")
    build.add_argument("--architecture", type=Path, required=True)
    build.add_argument("--output", type=Path)
    build.add_argument("--backend", choices=("json", "cpp"), default="json")
    commands.add_parser("catalog", help="component class port definitions for architecture editors")
    args = parser.parse_args()
    try:
        if args.command == "catalog":
            print(json.dumps(component_catalog(), ensure_ascii=False, indent=2))
            return
        if args.command == "generate":
            print(generate(args.architecture, args.output, backend=args.backend))
            return
        sources = {k: getattr(args, k).resolve() for k in ("architecture", "workload", "mapping")}
        if args.output and args.output.resolve() in sources.values():
            raise ValueError("output must not overwrite an input")
        architecture = Architecture.from_dict(read_json(args.architecture))
        workload = Workload.from_dict(read_json(args.workload))
        result = build_plan(architecture, workload, read_json(args.mapping))
        result["source_sha256"] = {k: hashlib.sha256(p.read_bytes()).hexdigest() for k, p in sources.items()}
        output = json.dumps(result, indent=2, ensure_ascii=False, allow_nan=False) + "\n"
        if args.output:
            args.output.parent.mkdir(parents=True, exist_ok=True)
            args.output.write_text(output, encoding="utf-8")
        else:
            print(output, end="")
    except (ValueError, OSError) as error:
        parser.exit(2, f"archsearch: {error}\n")


if __name__ == "__main__":
    main()
