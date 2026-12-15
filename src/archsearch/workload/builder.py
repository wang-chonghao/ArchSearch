"""Python builder: context blocks record loops once, without Python AST magic."""

from contextlib import contextmanager

from archsearch.components.models import BufferCache, Cache, Compute, Storage
from archsearch.validation import name, require

from .ir import DTYPE_BYTES, Block, Event, Expr, Operation, Role, Tensor, region


class Program:
    def __init__(self, identifier):
        self.id = name(identifier)
        self.roles = {}
        self.tensors = {}
        self.routes = {}
        self.body = []
        self._stack = [self.body]
        self._next = 0
        self._symbols = set()
        self._events = {}
        self.constraints = []

    def require(self, condition, message):
        """Record a binding-time precondition, e.g. tile divisibility."""
        self.constraints.append((condition, message))

    def role(self, identifier, component_type, *, kind=None, port=None):
        name(identifier)
        require(identifier not in self.roles, f"duplicate role {identifier}")
        require(
            component_type in (Compute, Storage, BufferCache, Cache)
            or isinstance(component_type, type)
            and issubclass(component_type, Storage),
            "role must reference a supported component class",
        )
        require(kind is None or component_type is Storage, "kind applies only to Storage roles")
        require(kind in (None, "buffer", "memory", "cache", "register"), "unknown storage kind")
        require(
            port is None or component_type is BufferCache and port in ("buffer", "cache"),
            "port applies to BufferCache.buffer/cache",
        )
        result = Role(identifier, component_type, kind, port)
        self.roles[identifier] = result
        return result

    def _role(self, value):
        require(
            isinstance(value, Role) and self.roles.get(value.name) is value,
            "role belongs to a different program",
        )

    def param(self, identifier):
        name(identifier)
        require(identifier not in self._symbols, f"duplicate symbol {identifier}")
        self._symbols.add(identifier)
        return Expr("var", (identifier,))

    @staticmethod
    def minimum(a, b):
        return Expr("min", (a, b))

    def tensor(self, identifier, shape, dtype, storage, *, initialized=False, cache_tile_shape=None):
        self._role(storage)
        require(storage.component_type is not Compute, "tensor requires a storage role")
        require(dtype in DTYPE_BYTES, f"unsupported dtype {dtype}")
        require(type(initialized) is bool, "initialized must be boolean")
        require(bool(shape), "tensor needs a shape")
        require(identifier not in self.tensors, f"duplicate tensor {identifier}")
        if cache_tile_shape is not None:
            cache_tile_shape = tuple(cache_tile_shape)
            require(len(cache_tile_shape) == len(shape) and
                    all(type(n) is int and n > 0 for n in cache_tile_shape), "invalid cache_tile_shape")
        result = Tensor(name(identifier), tuple(shape), dtype, storage, initialized, cache_tile_shape)
        self.tensors[identifier] = result
        return result

    def route(self, identifier, source, target, *, access="read"):
        self._role(source)
        self._role(target)
        require(access in ("read", "write"), "invalid route access")
        require(identifier not in self.routes, f"duplicate route {identifier}")
        self.routes[name(identifier)] = (source, target, access)
        return identifier

    @contextmanager
    def _block(self, kind, identifier, extents):
        name(identifier)
        axes = tuple(f"@{self._next}.{i}" for i in range(len(extents)))
        self._next += 1
        block = Block(kind, identifier, axes, tuple(extents), [])
        self._stack[-1].append(block)
        self._stack.append(block.body)
        try:
            values = tuple(Expr("var", (axis,)) for axis in axes)
            yield values if kind == "task" else values[0]
        finally:
            self._stack.pop()

    def task(self, identifier, *, grid):
        require(bool(grid), "task grid cannot be empty")
        return self._block("task", identifier, grid)

    def loop(self, identifier, count):
        return self._block("loop", identifier, (count,))

    def _region(self, value):
        value = region(value)
        require(self.tensors.get(value.tensor.name) is value.tensor, "foreign tensor")
        return value

    def _op(self, kind, *, stream, depends=(), **attrs):
        require(
            all(isinstance(e, Event) and self._events.get(e.index) is e for e in depends),
            "depends requires event handles from this program",
        )
        token = Event(self._next)
        self._next += 1
        self._events[token.index] = token
        self._stack[-1].append(
            Operation(token, kind, dict(stream=name(stream), depends=tuple(depends), **attrs))
        )
        return token

    def copy(self, source, target, *, route, mode="async", stream="load", depends=()):
        require(route in self.routes, f"unknown route {route}")
        require(mode in ("sync", "async"), "invalid transfer mode")
        return self._op(
            "transfer",
            stream=stream,
            depends=depends,
            source=self._region(source),
            target=self._region(target),
            route=route,
            mode=mode,
        )

    def compute(
        self,
        unit,
        operation,
        *,
        reads=(),
        writes=(),
        work,
        work_unit="element_op",
        stream="compute",
        depends=(),
    ):
        self._role(unit)
        require(unit.component_type is Compute, "compute requires Compute role")
        require(work_unit in ("FLOP", "element_op"), "invalid work unit")
        return self._op(
            "compute",
            stream=stream,
            depends=depends,
            unit=unit,
            operation=name(operation),
            reads=tuple(map(self._region, reads)),
            writes=tuple(map(self._region, writes)),
            work=work,
            work_unit=work_unit,
        )

    def matmul(self, unit, a, b, output, *, operation, accumulate=False, stream="compute", depends=()):
        self._role(unit)
        require(unit.component_type is Compute, "matmul requires Compute role")
        return self._op(
            "matmul",
            stream=stream,
            depends=depends,
            unit=unit,
            operation=name(operation),
            a=self._region(a),
            b=self._region(b),
            output=self._region(output),
            accumulate=accumulate,
        )

    def wait(self, *events, stream="compute"):
        require(bool(events), "wait needs completion events")
        return self._op("wait", stream=stream, depends=events)

    def compile(self, architecture, mapping, *, parameters=None, max_tasks=10000):
        from .lowering import compile_program

        require(len(self._stack) == 1, "cannot compile an unfinished context block")
        if "dispatch" in mapping:
            from .dispatch import compile_dispatch

            return compile_dispatch(self, architecture, mapping, parameters or {}, max_tasks)
        return compile_program(self, architecture, mapping, parameters or {}, max_tasks)
