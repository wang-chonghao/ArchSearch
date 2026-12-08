"""Prove when tile indices only translate regions, permitting template reuse.

Unsupported index expressions fall back to ordinary compilation. No sampling or
shape guesses: loop bounds, work, allocation sizes and relative aliases must be
invariant, and every reference to a tensor must share the same translation.
"""

from copy import copy
from .ir import Block, Expr, Region, evaluate


def translation_model(program, block, parameters):
    axes = tuple(block.axes)
    zero = (0,) * len(axes)
    shifts = {}

    def coefficients(value):
        if not isinstance(value, Expr):
            return zero
        if value.op == "var":
            return tuple(int(value.args[0] == axis) for axis in axes)
        parts = [coefficients(arg) for arg in value.args]
        if all(part == zero for part in parts):
            return zero
        if value.op in ("add", "sub"):
            sign = 1 if value.op == "add" else -1
            return tuple(a + sign * b for a, b in zip(*parts))
        if value.op == "mul" and len(parts) == 2:
            left, right = parts
            if left == zero:
                scale, part = evaluate(value.args[0], parameters), right
            elif right == zero:
                scale, part = evaluate(value.args[1], parameters), left
            else:
                raise ValueError("nonlinear tile offset")
            if type(scale) is not int:
                raise ValueError("noninteger tile stride")
            return tuple(scale * v for v in part)
        raise ValueError("unsupported tile-dependent expression")

    def visit(value):
        if isinstance(value, Region):
            translation = []
            for start, stop in value.bounds:
                a, b = coefficients(start), coefficients(stop)
                if a != b:
                    raise ValueError("tile-dependent region extent")
                translation.append(a)
            translation = tuple(translation)
            if value.tensor.name in shifts and shifts[value.tensor.name] != translation:
                raise ValueError("relative aliases change with tile index")
            shifts[value.tensor.name] = translation
        elif isinstance(value, Expr):
            if coefficients(value) != zero:
                raise ValueError("tile-dependent operation or allocation")
        elif isinstance(value, dict):
            for item in value.values():
                visit(item)
        elif isinstance(value, (tuple, list)):
            for item in value:
                visit(item)

    def walk(nodes):
        for node in nodes:
            if isinstance(node, Block):
                visit(node.extents)
                walk(node.body)
            else:
                visit(node.attrs)

    try:
        for tensor in program.tensors.values():
            visit(tensor.shape)
        for expression, _ in program.constraints:
            visit(expression)
        walk(block.body)
    except (ValueError, TypeError, KeyError):
        return None
    return shifts


def relocate(compiled, shifts, origin, indices, program, parameters):
    delta = [a - b for a, b in zip(indices, origin)]
    if not any(delta):
        return compiled
    regions = {}
    for key, info in compiled.plan["data_regions"].items():
        offsets = [sum(c * d for c, d in zip(axis, delta)) for axis in shifts[info["tensor"]]]
        bounds = [[a + offset, b + offset] for (a, b), offset in zip(info["bounds"], offsets)]
        shape = [evaluate(dim, parameters) for dim in program.tensors[info["tensor"]].shape]
        if not all(0 <= a < b <= extent for (a, b), extent in zip(bounds, shape)):
            raise ValueError(f"{info['tensor']}: relocated slice outside tensor bounds")
        regions[key] = {**info, "bounds": bounds}
    result = copy(compiled)
    result.plan = {**compiled.plan, "data_regions": regions}
    return result
