"""Select an architecture instance, then prepare workload simulation."""

import argparse
import json
import runpy
from pathlib import Path

from archsearch.architecture.instance import ArchitectureInstance
from archsearch.io import read_json
from archsearch.simulation.runtime import Simulator
from archsearch.validation import require


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    inspect = commands.add_parser("inspect", help="inspect a selected architecture")
    inspect.add_argument("--instance", type=Path, required=True)
    plan = commands.add_parser("plan", help="bind a workload; no timing engine yet")
    plan.add_argument("--instance", type=Path, required=True)
    plan.add_argument("--workload", type=Path, required=True)
    plan.add_argument("--mapping", type=Path, required=True)
    plan.add_argument("--output", type=Path)
    run = commands.add_parser("run", help="simulate tile DAG with full-miss routes")
    run.add_argument("--instance", type=Path, required=True)
    run.add_argument("--workload", type=Path, required=True)
    run.add_argument("--mapping", type=Path, required=True)
    run.add_argument("--output", type=Path)
    run.add_argument("--timeline", type=Path, help="write a standalone HTML resource timeline")
    args = parser.parse_args()
    try:
        instance = ArchitectureInstance.load(args.instance)
        output = getattr(args, "output", None)
        timeline = getattr(args, "timeline", None)
        destinations = [path.resolve() for path in (output, timeline) if path is not None]
        manifest = read_json(instance.directory / "manifest.json")
        protected = {instance.directory / name for name in manifest["files"]}
        protected.add(instance.directory / "manifest.json")
        if args.command != "inspect":
            protected.update((args.workload.resolve(), args.mapping.resolve()))
        require(len(set(destinations)) == len(destinations), "JSON and timeline outputs must be distinct")
        require(not set(destinations) & protected, "output must not overwrite inputs or instance artifacts")
        if args.command == "inspect":
            result = instance.describe()
        else:
            workload = (
                runpy.run_path(str(args.workload))["make_workload"]()
                if args.workload.suffix == ".py"
                else read_json(args.workload)
            )
            simulator = Simulator(instance)
            action = simulator.run if args.command == "run" else simulator.plan
            result = action(workload, read_json(args.mapping))
        if timeline is not None:
            from archsearch.simulation.timeline import write_timeline

            write_timeline(result, timeline)
        text = json.dumps(result, ensure_ascii=False, indent=2, allow_nan=False) + "\n"
        output = getattr(args, "output", None)
        if output:
            destination = output.resolve()
            manifest = read_json(instance.directory / "manifest.json")
            protected = {instance.directory / p for p in manifest["files"]}
            protected.add(instance.directory / "manifest.json")
            protected.update((args.workload.resolve(), args.mapping.resolve()))
            require(destination not in protected, "output must not overwrite inputs or instance artifacts")
            destination.parent.mkdir(parents=True, exist_ok=True)
            destination.write_text(text, encoding="utf-8")
        else:
            print(text, end="")
    except (ValueError, OSError) as error:
        parser.exit(2, f"archsearch simulator: {error}\n")
