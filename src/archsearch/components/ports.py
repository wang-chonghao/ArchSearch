"""Class-owned port definitions; instances reference existing physical resources."""

from dataclasses import dataclass


@dataclass(frozen=True)
class PortDefinition:
    name: str
    kind: str
    accesses: tuple[str, ...]
    endpoint_suffix: str = ""

    def to_dict(self):
        return dict(
            name=self.name, kind=self.kind, accesses=list(self.accesses), endpoint_suffix=self.endpoint_suffix
        )


@dataclass(frozen=True)
class Port:
    id: str
    component: str
    kind: str
    accesses: tuple[str, ...]
    endpoint: str | None
    resources: tuple[str, ...]

    def to_dict(self):
        return dict(
            id=self.id,
            component=self.component,
            kind=self.kind,
            accesses=list(self.accesses),
            endpoint=self.endpoint,
            resources=list(self.resources),
        )


class PortOwner:
    """Ports are views of a component; they do not create bandwidth or capacity."""

    PORTS = ()

    @property
    def ports(self):
        result = []
        for definition in self.PORTS:
            endpoint = self.id + definition.endpoint_suffix if definition.kind == "storage" else None
            resource = (
                "storage:" + endpoint
                if endpoint is not None
                else ("compute:" if definition.kind == "compute" else "link:") + self.id
            )
            resources = [resource]
            if endpoint is not None and getattr(self, "shared_bandwidth", None) is not None:
                resources.append("shared_storage:" + self.id)
            result.append(
                Port(
                    self.id + ":" + definition.name,
                    self.id,
                    definition.kind,
                    definition.accesses,
                    endpoint,
                    tuple(resources),
                )
            )
        return tuple(result)
