"""Non-reserving admission: tokens and slots are acquired atomically."""

from math import inf


class TransactionController:
    def __init__(self, model, bandwidth):
        self.model = model
        self.rates = {d: bandwidth[d] for d in ("read", "write")}
        if bandwidth["shared"]:
            self.rates["total"] = bandwidth["total"]
        self.tokens = {d: model.get("initial_tokens_bytes", model["burst_bytes"]) for d in self.rates}
        self.time = 0.0
        self.outstanding = self.peak = self.issued = 0
        self.last_unit = None

    def update(self, now):
        for direction, rate in self.rates.items():
            self.tokens[direction] = min(
                self.model["burst_bytes"], self.tokens[direction] + (now - self.time) * rate
            )
        self.time = now

    def deadline(self, now, size, access):
        self.update(now)
        if self.outstanding >= self.model["max_outstanding"]:
            return inf
        directions = [access] + (["total"] if "total" in self.rates else [])
        return now + max(max(0, size - self.tokens[d]) / self.rates[d] for d in directions)

    def admit(self, now, size, access, unit):
        self.update(now)
        for direction in [access] + (["total"] if "total" in self.rates else []):
            self.tokens[direction] = max(0, self.tokens[direction] - size)
        self.outstanding += 1
        self.peak = max(self.peak, self.outstanding)
        self.issued += 1
        self.last_unit = unit

    def complete(self):
        self.outstanding -= 1

    def ordered(self, keys, nodes):
        units = sorted({nodes[key]["unit"] for key in keys})
        if self.last_unit in units:
            cut = units.index(self.last_unit) + 1
            units = units[cut:] + units[:cut]
        queues = {unit: [key for key in keys if nodes[key]["unit"] == unit] for unit in units}
        result = []
        while any(queues.values()):
            for unit in units:
                if queues[unit]:
                    result.append(queues[unit].pop(0))
        return result
