"""Unit-fair allocation and aggregate byte-credit reservations."""

from collections import Counter

from archsearch.validation import fields, number, require


def validate_model(raw, links):
    if raw is None:
        return None
    fields(
        raw,
        ("kind", "units"),
        (
            "burst_bytes",
            "initial_tokens_bytes",
            "mode",
            "transaction_bytes",
            "cache_line_bytes",
            "max_outstanding",
            "response_latency_seconds",
        ),
    )
    require(raw["kind"] in ("static", "dynamic", "token_bucket"), "unknown bandwidth model")
    require(
        isinstance(raw["units"], dict) and set(raw["units"]) == set(links),
        "units must map every pool link to its downstream unit",
    )
    require(all(isinstance(v, str) and v for v in raw["units"].values()), "invalid unit identity")
    if raw["kind"] == "token_bucket":
        burst = number(raw.get("burst_bytes"), "burst_bytes")
        initial = number(raw.get("initial_tokens_bytes", burst), "initial_tokens_bytes", zero=True)
        require(initial <= burst, "initial tokens exceed burst")
        mode = raw.get("mode", "tile")
        require(mode in ("tile", "transaction"), "unknown token mode")
        transaction_fields = (
            "transaction_bytes",
            "cache_line_bytes",
            "max_outstanding",
            "response_latency_seconds",
        )
        if mode == "transaction":
            for key in transaction_fields[:-1]:
                number(raw.get(key), key, integer=True)
            number(raw.get("response_latency_seconds"), "response_latency_seconds", zero=True)
            require(
                raw["cache_line_bytes"] % raw["transaction_bytes"] == 0,
                "cache line must be divisible by transaction size",
            )
            require(burst >= raw["transaction_bytes"], "bucket cannot hold one transaction")
        else:
            require(
                not set(raw).intersection(transaction_fields),
                "transaction parameters require transaction mode",
            )
    else:
        require(
            not set(raw).intersection(
                (
                    "burst_bytes",
                    "initial_tokens_bytes",
                    "mode",
                    "transaction_bytes",
                    "cache_line_bytes",
                    "max_outstanding",
                    "response_latency_seconds",
                )
            ),
            "tokens require token_bucket",
        )
    return raw


def fair_rates(rate, units, enabled=None):
    counts = Counter(units.values())
    divisor = len(enabled) if enabled is not None else len(counts)
    require(divisor > 0, "empty enabled unit set")
    return {request: rate / divisor / counts[unit] for request, unit in units.items()}


class TokenBucket:
    def __init__(self, rate, burst, initial):
        self.rate, self.burst, self.tokens, self.time = rate, burst, initial, 0.0

    def reserve(self, now, size):
        # Aggregate a tile's chunks: never require size <= bucket capacity.
        start = max(now, self.time)
        self.tokens = min(self.burst, self.tokens + max(0, now - self.time) * self.rate)
        wait = max(0, size - self.tokens) / self.rate
        self.tokens = max(0, self.tokens - size)
        self.time = start + wait
        return self.time
