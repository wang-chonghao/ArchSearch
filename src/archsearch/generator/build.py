"""Generate architecture instances independently of workload simulation."""

import hashlib
import json
from pathlib import Path
import re
import tempfile

from archsearch.archdsl import compile_architecture
from archsearch.io import read_json
from archsearch.validation import require


def dump(path, value):
    path.write_text(json.dumps(value, ensure_ascii=False, indent=2, allow_nan=False) + "\n", encoding="utf-8")


def generate(source, output=None, *, backend="json"):
    require(backend in ("json", "cpp"), "unsupported architecture backend")
    source = Path(source)
    source_bytes = source.read_bytes()
    expanded, architecture = compile_architecture(read_json(source))
    if output is None:
        require(
            re.fullmatch(r"[A-Za-z0-9_][A-Za-z0-9_.-]*", architecture.id),
            "architecture id is not a directory name; specify --output",
        )
        output = Path("architecture_instances") / (architecture.id + ("_cpp" if backend == "cpp" else ""))
    output = Path(output).absolute()
    require(not output.exists(), f"instance directory already exists: {output}; select a new output")
    output.parent.mkdir(parents=True, exist_ok=True)
    # Publish only after all artifacts have been written. Never overwrite an existing instance.
    with tempfile.TemporaryDirectory(prefix=".archsearch-", dir=output.parent) as temporary:
        stage = Path(temporary) / "instance"
        stage.mkdir()
        (stage / "source.json").write_bytes(source_bytes)
        dump(stage / "architecture.json", expanded)
        (stage / "README.md").write_text(
            "# " + architecture.id + "\n\n"
            "Generated architecture instance: components, connections and resource constraints.\n\n"
            "Select this directory with --instance in the shared simulators/run.py entry.\n"
            "No workload, mapping, simulation entry or execution state is stored here.\n",
            encoding="utf-8",
        )
        artifacts = {"source.json", "architecture.json", "README.md"}
        if backend == "cpp":
            from archsearch.generator.cpp import emit_cpp

            artifacts.update(emit_cpp(architecture, stage))
        dump(
            stage / "manifest.json",
            dict(
                schema="archsearch.architecture-instance.v1",
                architecture=architecture.id,
                backend=backend,
                model_api="archsearch.architecture.v1",
                status="assembled",
                files={p: hashlib.sha256((stage / p).read_bytes()).hexdigest() for p in sorted(artifacts)},
            ),
        )
        stage.rename(output)
    return output
