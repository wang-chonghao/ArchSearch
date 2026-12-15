"""Whole-tile cache policy decisions, independent of transport timing."""
from archsearch.validation import require

DEFAULT_WRITE = "write_evict"
DEFAULT_ALLOCATE = "no_write_allocate"


def write_options(raw):
    write = raw.get("write_policy", DEFAULT_WRITE)
    allocate = raw.get("write_allocate_policy", DEFAULT_ALLOCATE)
    require(write in ("write_back", "write_through", "write_evict"), "unknown write_policy")
    require(allocate in ("no_write_allocate", "fetch_on_write"), "unknown write_allocate_policy")
    require(write != "write_evict" or allocate == DEFAULT_ALLOCATE,
            "write_evict requires no_write_allocate")
    require(raw.get("replacement_policy", "lru") != "always_miss" or
            (write, allocate) == (DEFAULT_WRITE, DEFAULT_ALLOCATE),
            "always_miss cannot retain writes")
    return dict(write_policy=write, write_allocate_policy=allocate)


def decide_write(options, hit, fits):
    """Return whether to retain the tile and whether it absorbs this write."""
    policy = options.get("write_policy", DEFAULT_WRITE)
    allocate = options.get("write_allocate_policy", DEFAULT_ALLOCATE) == "fetch_on_write"
    keep = fits and policy != "write_evict" and (hit or allocate)
    return keep, keep and policy == "write_back"
