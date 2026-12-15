"""Load a generated architecture description; no workload execution state."""

import hashlib
from pathlib import Path

from archsearch.architecture.model import Architecture
from archsearch.components.models import Compute, Interconnect, Register
from archsearch.io import read_json
from archsearch.validation import fields, require


class ArchitectureInstance:
    """Immutable component assembly, independent of any workload."""

    def __init__(self, directory, architecture):
        self.directory = directory
        self.architecture = architecture

    @classmethod
    def load(cls, directory):
        directory = Path(directory).resolve()
        manifest = read_json(directory / "manifest.json")
        fields(manifest, ("schema", "architecture", "model_api", "status", "files"), ("backend",))
        require(manifest["schema"] == "archsearch.architecture-instance.v1", "unsupported instance schema")
        require(manifest["model_api"] == "archsearch.architecture.v1", "unsupported architecture model API")
        require(manifest["status"] == "assembled", "instance is not assembled")
        backend = manifest.get("backend", "json")
        require(backend in ("json", "cpp"), "unsupported architecture backend")
        artifacts = {"source.json", "architecture.json", "README.md"}
        if backend == "cpp":
            from archsearch.generator.cpp import CPP_ARTIFACTS

            artifacts.update(CPP_ARTIFACTS)
        require(
            isinstance(manifest["files"], dict) and manifest["files"].keys() == artifacts,
            "invalid instance artifact manifest",
        )
        for name, expected in manifest["files"].items():
            actual = hashlib.sha256((directory / name).read_bytes()).hexdigest()
            require(actual == expected, f"instance artifact changed: {name}; regenerate from DSL")
        architecture = Architecture.from_dict(read_json(directory / "architecture.json"))
        require(architecture.id == manifest["architecture"], "instance architecture identity mismatch")
        return cls(directory, architecture)

    def describe(self):
        architecture = self.architecture
        return dict(
            schema="archsearch.instance-description.v1",
            architecture=architecture.id,
            status="assembled",
            components=list(architecture.components),
            ports={key: port.to_dict() for key, port in architecture.ports.items()},
            port_aliases=dict(architecture.port_aliases),
            link_ports=dict(architecture.link_ports),
            compute_port_access=dict(architecture.compute_port_access),
            groups={
                key: dict(template=g.template, parent=g.parent, members=g.members)
                for key, g in architecture.groups.items()
            },
            registers={
                c.id: dict(
                    capacity_bytes=c.capacity_bytes,
                    word_bytes=c.word_bytes,
                    register_count=c.register_count,
                    allocation_granularity_bytes=c.allocation_granularity_bytes,
                    bandwidth=None if c.bandwidth is None else c.bandwidth.to_dict(),
                    latency_seconds=c.latency_seconds,
                )
                for c in architecture.components.values()
                if isinstance(c, Register)
            },
            compute_resources=[c.id for c in architecture.components.values() if isinstance(c, Compute)],
            storage_endpoints=list(architecture.endpoints),
            links=[
                dict(id=c.id, src=c.src, dst=c.dst)
                for c in architecture.components.values()
                if isinstance(c, Interconnect)
            ],
            compute_access=dict(architecture.compute_access),
            bandwidth_ports={
                p.id: dict(owner=p.id.rsplit(":", 1)[0], links=p.links, bandwidth=p.bandwidth.total,
                           policy=p.model["kind"] if p.model else "per_request",
                           parameters={k: v for k, v in (p.model or {}).items() if k != "kind"})
                for p in architecture.bandwidth_ports.values()
            },
        )
