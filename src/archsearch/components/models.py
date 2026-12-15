"""Immutable component descriptions; one Compute instance is one execution resource."""

from dataclasses import dataclass, field

from archsearch.components.bandwidth import Bandwidth
from archsearch.models.cache.write_policy import DEFAULT_WRITE, DEFAULT_ALLOCATE, write_options
from archsearch.components.ports import PortDefinition, PortOwner
from archsearch.validation import fields, name, number, require


@dataclass(frozen=True)
class Capability:
    operation: str
    rate: float
    unit: str


@dataclass(frozen=True)
class Compute(PortOwner):
    PORTS = (PortDefinition("inputs", "compute", ("read",)), PortDefinition("outputs", "compute", ("write",)))

    id: str
    operations: tuple[Capability, ...]

    def capability(self, operation):
        for capability in self.operations:
            if capability.operation == operation:
                return capability
        raise ValueError(f"{self.id}: unsupported operation {operation}")


@dataclass(frozen=True)
class Storage(PortOwner):
    PORTS = (PortDefinition("data", "storage", ("read", "write")),)

    id: str
    kind: str
    capacity_bytes: int
    bandwidth: Bandwidth
    latency_seconds: float = field(default=0.0, kw_only=True)


@dataclass(frozen=True)
class Register(Storage):
    """Register file: capacity exists independently of modeled access cost."""

    bandwidth: Bandwidth | None = field(default=None, kw_only=True)
    latency_seconds: float | None = field(default=None, kw_only=True)
    word_bytes: int | None = field(default=None, kw_only=True)
    allocation_granularity_bytes: int | None = field(default=None, kw_only=True)

    @property
    def register_count(self):
        return None if self.word_bytes is None else self.capacity_bytes // self.word_bytes


@dataclass(frozen=True)
class Cache(Storage):
    hit_policy: str
    miss_policy: str
    replacement_policy: str = field(default="always_miss", kw_only=True)
    write_policy: str = field(default=DEFAULT_WRITE, kw_only=True)
    write_allocate_policy: str = field(default=DEFAULT_ALLOCATE, kw_only=True)


@dataclass(frozen=True)
class BufferCache(PortOwner):
    PORTS = (
        PortDefinition("buffer", "storage", ("read", "write"), ".buffer"),
        PortDefinition("cache", "storage", ("read", "write"), ".cache"),
    )

    id: str
    capacity_bytes: int
    buffer_range: tuple[int, int]
    cache_range: tuple[int, int]
    buffer_bandwidth: Bandwidth
    cache_bandwidth: Bandwidth
    hit_policy: str
    miss_policy: str
    replacement_policy: str = field(default="always_miss", kw_only=True)
    write_policy: str = field(default=DEFAULT_WRITE, kw_only=True)
    write_allocate_policy: str = field(default=DEFAULT_ALLOCATE, kw_only=True)
    shared_bandwidth: Bandwidth | None = None


@dataclass(frozen=True)
class Interconnect(PortOwner):
    PORTS = (PortDefinition("src", "link", ("read",)), PortDefinition("dst", "link", ("write",)))

    id: str
    src: str
    dst: str
    bandwidth: Bandwidth
    latency_seconds: float


def capacity_range(value, context):
    require(isinstance(value, list) and len(value) == 2, f"{context}: expected [minimum, maximum]")
    low, high = (number(v, context, integer=True, zero=True) for v in value)
    require(low <= high, f"{context}: minimum exceeds maximum")
    return low, high


def parse_component(raw, policies):
    require(isinstance(raw, dict), "component: expected object")
    require(":" not in name(raw.get("id")), "component id cannot contain port separator :")
    kind = raw.get("type")
    common = ("id", "type")
    if kind == "compute":
        fields(raw, (*common, "operations"))
        require(isinstance(raw["operations"], dict) and raw["operations"], "compute: empty operation table")
        operations = []
        for operation, spec in raw["operations"].items():
            fields(spec, ("rate", "unit"), context=operation)
            require(spec["unit"] in ("FLOP/s", "element_op/s"), f"{operation}: unsupported rate unit")
            operations.append(Capability(name(operation), number(spec["rate"], operation), spec["unit"]))
        return Compute(name(raw["id"]), tuple(operations))
    if kind == "register":
        fields(
            raw,
            (*common, "capacity_bytes"),
            ("word_bytes", "allocation_granularity_bytes", "bandwidth", "latency_seconds"),
        )
        capacity = number(raw["capacity_bytes"], "register capacity", integer=True)
        word = raw.get("word_bytes")
        grain = raw.get("allocation_granularity_bytes")
        for key, value in (("word_bytes", word), ("allocation_granularity_bytes", grain)):
            if value is not None:
                number(value, key, integer=True)
                require(value <= capacity, f"{key} exceeds register capacity")
        if word is not None:
            require(capacity % word == 0, "register capacity must be divisible by word_bytes")
            require(grain is None or grain % word == 0, "register allocation grain must align to word_bytes")
        latency = raw.get("latency_seconds")
        if latency is not None:
            number(latency, "register latency", zero=True)
        bandwidth = raw.get("bandwidth")
        return Register(
            name(raw["id"]),
            kind,
            capacity,
            word_bytes=word,
            allocation_granularity_bytes=grain,
            bandwidth=None if bandwidth is None else Bandwidth.from_dict(bandwidth),
            latency_seconds=latency,
        )
    if kind in ("buffer", "memory", "cache"):
        required = (*common, "capacity_bytes", "bandwidth")

        fields(
            raw,
            required,
            ("latency_seconds", "replacement_policy", "hit_policy", "miss_policy",
             "write_policy", "write_allocate_policy") if kind == "cache" else ("latency_seconds",),
        )
        latency = number(raw.get("latency_seconds", 0), "storage latency", zero=True)
        base = (
            name(raw["id"]),
            kind,
            number(raw["capacity_bytes"], "capacity", integer=True),
            Bandwidth.from_dict(raw["bandwidth"]),
        )
        if kind != "cache":
            return Storage(*base, latency_seconds=latency)
        require(("hit_policy" in raw) == ("miss_policy" in raw), "legacy cache policies must be paired")
        hit = name(raw.get("hit_policy", "writethrough_hit"))
        miss = name(raw.get("miss_policy", "writethrough_miss"))
        policies.pair(hit, miss)
        return Cache(*base, hit, miss, latency_seconds=latency, replacement_policy=replacement(raw), **write_options(raw))
    if kind == "buffer_cache":
        fields(
            raw,
            (
                *common,
                "capacity_bytes",
                "buffer_range",
                "cache_range",
                "buffer_bandwidth",
                "cache_bandwidth",
            ),
            ("shared_bandwidth", "replacement_policy", "hit_policy", "miss_policy",
             "write_policy", "write_allocate_policy"),
        )
        capacity = number(raw["capacity_bytes"], "capacity", integer=True)
        br, cr = (capacity_range(raw[k], k) for k in ("buffer_range", "cache_range"))
        require(
            br[1] <= capacity and cr[1] <= capacity and br[0] + cr[0] <= capacity,
            "buffer_cache: infeasible capacity ranges",
        )
        require(("hit_policy" in raw) == ("miss_policy" in raw), "legacy cache policies must be paired")
        hit = name(raw.get("hit_policy", "writethrough_hit"))
        miss = name(raw.get("miss_policy", "writethrough_miss"))
        policies.pair(hit, miss)
        return BufferCache(
            name(raw["id"]),
            capacity,
            br,
            cr,
            Bandwidth.from_dict(raw["buffer_bandwidth"]),
            Bandwidth.from_dict(raw["cache_bandwidth"]),
            hit,
            miss,
            Bandwidth.from_dict(raw["shared_bandwidth"]) if "shared_bandwidth" in raw else None,
            replacement_policy=replacement(raw), **write_options(raw),
        )
    if kind == "interconnect":
        fields(raw, (*common, "src", "dst", "bandwidth", "latency_seconds"))
        return Interconnect(
            name(raw["id"]),
            name(raw["src"]),
            name(raw["dst"]),
            Bandwidth.from_dict(raw["bandwidth"]),
            number(raw["latency_seconds"], "latency", zero=True),
        )
    require(False, f"unknown component type: {kind}")


COMPONENT_TYPES = {
    "compute": Compute,
    "register": Register,
    "buffer": Storage,
    "memory": Storage,
    "cache": Cache,
    "buffer_cache": BufferCache,
    "interconnect": Interconnect,
}


def component_catalog():
    """Frontend port metadata comes from the component classes themselves."""
    return {kind: {"ports": [p.to_dict() for p in cls.PORTS]} for kind, cls in COMPONENT_TYPES.items()}


def replacement(raw):
    legacy = "hit_policy" in raw and "write_policy" not in raw and "write_allocate_policy" not in raw
    policy = raw.get("replacement_policy", "always_miss" if legacy else "lru")
    require(policy in ("always_miss", "lru"), "unknown replacement policy")
    return policy
