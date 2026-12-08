"""Shared configuration errors and deterministic graph validation."""

import math


class ModelError(ValueError):
    pass


def require(condition, message):
    if not condition:
        raise ModelError(message)


def fields(value, required, optional=(), context="object"):
    require(isinstance(value, dict), f"{context}: expected an object")
    missing = set(required) - value.keys()
    extra = value.keys() - set(required) - set(optional)
    require(not missing, f"{context}: missing fields {sorted(missing)}")
    require(not extra, f"{context}: unknown fields {sorted(extra)}")
    return value


def name(value, context="id"):
    require(isinstance(value, str) and bool(value.strip()), f"{context}: expected nonempty string")
    return value


def number(value, context, *, integer=False, zero=False):
    valid = type(value) is int if integer else type(value) in (int, float)
    require(
        valid and (type(value) is int or math.isfinite(value)) and (value >= 0 if zero else value > 0),
        f"{context}: expected {'nonnegative' if zero else 'positive'} {'integer' if integer else 'number'}",
    )
    return value


def sequence(value, context):
    require(isinstance(value, list), f"{context}: expected array")
    return value


def names(value, context):
    items = tuple(name(v, context) for v in sequence(value, context))
    require(len(set(items)) == len(items), f"{context}: duplicate references")
    return items


def unique(items, context):
    result = {}
    for item in items:
        require(item.id not in result, f"{context}: duplicate id {item.id}")
        result[item.id] = item
    return result


def ancestors(edges):
    """Validate completion dependencies, preserving declaration order among ready nodes."""
    for key, deps in edges.items():
        require(set(deps) <= edges.keys(), f"{key}: unknown dependency {set(deps) - edges.keys()}")
    result = {}
    pending = dict(edges)
    while pending:
        ready = [key for key, deps in pending.items() if set(deps) <= result.keys()]
        require(bool(ready), f"dependency cycle among {list(pending)}")
        for key in ready:
            deps = pending.pop(key)
            result[key] = frozenset(deps).union(*(result[d] for d in deps))
    return result
