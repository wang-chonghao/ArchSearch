"""Architecture-neutral, structured workload descriptions (no execution timings)."""

import operator
from dataclasses import dataclass
from math import prod

from archsearch.validation import require


@dataclass(frozen=True)
class Expr:
    op: str
    args: tuple

    def __add__(self, other):
        return Expr("add", (self, other))

    def __radd__(self, other):
        return Expr("add", (other, self))

    def __sub__(self, other):
        return Expr("sub", (self, other))

    def __rsub__(self, other):
        return Expr("sub", (other, self))

    def __mul__(self, other):
        return Expr("mul", (self, other))

    def __rmul__(self, other):
        return Expr("mul", (other, self))

    def __floordiv__(self, other):
        return Expr("div", (self, other))

    def __mod__(self, other):
        return Expr("mod", (self, other))

    def __gt__(self, other):
        return Expr("gt", (self, other))

    def __lt__(self, other):
        return Expr("lt", (self, other))

    def equals(self, other):
        return Expr("eq", (self, other))

    def __bool__(self):
        raise ValueError("Symbolic expressions cannot control Python if/for; use structured loop/task.")


def evaluate(value, env):
    if not isinstance(value, Expr):
        return value
    if value.op == "var":
        require(value.args[0] in env, f"unbound symbol {value.args[0]}")
        return env[value.args[0]]
    functions = dict(
        add=operator.add,
        sub=operator.sub,
        mul=operator.mul,
        div=operator.floordiv,
        mod=operator.mod,
        gt=operator.gt,
        lt=operator.lt,
        eq=operator.eq,
        min=min,
    )
    return functions[value.op](*(evaluate(arg, env) for arg in value.args))


DTYPE_BYTES = dict(
    fp16=2,
    float16=2,
    bf16=2,
    bfloat16=2,
    fp32=4,
    float32=4,
    fp64=8,
    float64=8,
    int8=1,
    uint8=1,
    int16=2,
    int32=4,
    int64=8,
)


@dataclass(frozen=True)
class Role:
    name: str
    component_type: type
    kind: str | None = None
    port: str | None = None


@dataclass(frozen=True)
class Tensor:
    name: str
    shape: tuple
    dtype: str
    role: Role
    initialized: bool = False
    cache_tile_shape: tuple | None = None

    def __getitem__(self, indices):
        indices = indices if isinstance(indices, tuple) else (indices,)
        require(len(indices) <= len(self.shape), "too many tensor indices")
        indices += (slice(None),) * (len(self.shape) - len(indices))
        bounds, squeezed = [], []
        for axis, (index, extent) in enumerate(zip(indices, self.shape)):
            if isinstance(index, slice):
                require(index.step in (None, 1), "only contiguous unit-step slices are supported")
                bounds.append(
                    (0 if index.start is None else index.start, extent if index.stop is None else index.stop)
                )
            else:
                bounds.append((index, index + 1))
                squeezed.append(axis)
        return Region(self, tuple(bounds), tuple(squeezed))


@dataclass(frozen=True)
class Region:
    tensor: Tensor
    bounds: tuple
    squeezed: tuple = ()

    def shape(self, env):
        return tuple(hi - lo for axis, (lo, hi) in enumerate(self.concrete(env)) if axis not in self.squeezed)

    def concrete(self, env):
        shape = tuple(evaluate(v, env) for v in self.tensor.shape)
        bounds = tuple(tuple(evaluate(v, env) for v in pair) for pair in self.bounds)
        for size, (lo, hi) in zip(shape, bounds):
            require(type(size) is int and size > 0, "tensor extents must be positive integers")
            require(
                type(lo) is int and type(hi) is int and 0 <= lo < hi <= size,
                f"{self.tensor.name}: invalid or empty region {bounds}, shape={shape}",
            )
        return bounds


def region(value):
    require(isinstance(value, (Tensor, Region)), "expected Tensor or Region")
    return value[:] if isinstance(value, Tensor) else value


def elements(bounds):
    return prod(hi - lo for lo, hi in bounds)


@dataclass(frozen=True)
class Event:
    index: int


@dataclass
class Block:
    kind: str
    name: str
    axes: tuple
    extents: tuple
    body: list


@dataclass(frozen=True)
class Operation:
    event: Event
    kind: str
    attrs: dict
