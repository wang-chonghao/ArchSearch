"""Directional byte service budgets, independent of topology and transfer mode."""

from dataclasses import dataclass

from archsearch.validation import fields, number, require


@dataclass(frozen=True)
class Bandwidth:
    """r <= read, w <= write, and optionally r + w <= total (all byte/s)."""

    read: float
    write: float
    shared: bool
    total: float | None = None

    def __post_init__(self):
        number(self.read, "bandwidth.read", zero=True)
        number(self.write, "bandwidth.write", zero=True)
        require(self.read > 0 or self.write > 0, "bandwidth: both directions are disabled")
        require(type(self.shared) is bool, "bandwidth.shared: expected boolean")
        if self.shared:
            number(self.total, "bandwidth.total")
        else:
            require(self.total is None, "bandwidth.total: only valid when shared is true")

    @classmethod
    def from_dict(cls, raw):
        fields(raw, ("read", "write", "shared"), ("total",), context="bandwidth")
        require(
            raw["shared"] is True or "total" not in raw, "bandwidth.total: only valid when shared is true"
        )
        return cls(raw["read"], raw["write"], raw["shared"], raw.get("total"))

    def to_dict(self):
        result = dict(read=self.read, write=self.write, shared=self.shared)
        if self.shared:
            result["total"] = self.total
        return result

    def require_access(self, access, context):
        require(access in ("read", "write"), f"{context}: expected read or write access")
        require(getattr(self, access) > 0, f"{context}: {access} bandwidth is disabled")
