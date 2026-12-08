"""Strict JSON input. Duplicate object keys must not silently replace instances."""

import json
from pathlib import Path

from archsearch.validation import ModelError


def read_json(path):
    def pairs(items):
        result = {}
        for key, value in items:
            if key in result:
                raise ModelError(f"duplicate JSON key: {key}")
            result[key] = value
        return result

    try:
        return json.loads(Path(path).read_text(encoding="utf-8"), object_pairs_hook=pairs)
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise ModelError(f"cannot read {path}: {error}") from error
