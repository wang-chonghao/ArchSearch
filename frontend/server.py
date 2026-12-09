"""Local architecture editor; no arbitrary file access or workload execution."""

import argparse
import json
import re
import sys
import tempfile
import uuid
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "src"))


def catalog():
    from archsearch.components.models import component_catalog

    bw = {"read": 1e11, "write": 1e11, "shared": True, "total": 1e11}
    storage = {"capacity_bytes": 262144, "bandwidth": bw}
    policies = {
        "hit_policy": "writethrough_hit",
        "miss_policy": "writethrough_miss",
        "replacement_policy": "lru",
    }
    defaults = {
        "compute": {"operations": {"add.float32": {"rate": 1e11, "unit": "element_op/s"}}},
        "register": {"capacity_bytes": 524288},
        "buffer": storage,
        "memory": {**storage, "capacity_bytes": 1073741824},
        "cache": {**storage, **policies},
        "buffer_cache": {
            "capacity_bytes": 262144,
            "buffer_range": [0, 262144],
            "cache_range": [0, 262144],
            "buffer_bandwidth": bw,
            "cache_bandwidth": bw,
            **policies,
        },
        "interconnect": {"src": "", "dst": "", "bandwidth": bw, "latency_seconds": 0},
    }
    return {kind: {**entry, "defaults": defaults[kind]} for kind, entry in component_catalog().items()}


def validate(document):
    from archsearch.archdsl import compile_architecture
    from archsearch.architecture.instance import ArchitectureInstance

    expanded, architecture = compile_architecture(document)
    description = ArchitectureInstance(ROOT, architecture).describe()
    return {"document": expanded, "description": description}


def generate_candidate(document, candidate, root=ROOT):
    from archsearch.architecture.instance import ArchitectureInstance
    from archsearch.generator import generate

    if not isinstance(candidate, str) or not re.fullmatch(r"[A-Za-z0-9_-]{1,64}", candidate):
        raise ValueError("候选名称只能包含 1–64 个字母、数字、下划线或短横线")
    validate(document)
    parent = root / "architecture_instances" / "editor"
    parent.mkdir(parents=True, exist_ok=True)
    destination = parent / (candidate + "-" + uuid.uuid4().hex[:10])
    with tempfile.TemporaryDirectory(dir=parent, prefix=".source-") as temporary:
        source = Path(temporary) / "source.json"
        source.write_text(json.dumps(document, ensure_ascii=False, allow_nan=False), encoding="utf-8")
        generate(source, destination)
    ArchitectureInstance.load(destination)
    return {"path": str(destination), "message": "已生成并重新加载验证独立 JSON 架构实例"}


class Handler(BaseHTTPRequestHandler):
    def reply(self, status, value):
        payload = json.dumps(value, ensure_ascii=False, allow_nan=False).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(payload)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(payload)

    def trusted(self):
        allowed = {f"127.0.0.1:{self.server.server_port}", f"localhost:{self.server.server_port}"}
        host = self.headers.get("Host")
        origin = self.headers.get("Origin")
        return host in allowed and (origin is None or origin == "http://" + host)

    def do_GET(self):
        if not self.trusted():
            self.reply(403, {"error": "Local origin required"})
            return
        try:
            if self.path == "/api/catalog":
                self.reply(200, catalog())
            elif self.path in ("/api/preset/ppu15", "/api/preset/synthetic", "/api/preset/npu950dt_9582"):
                source = ROOT / (
                    {"ppu15":"ArchDSL/ppu15.json", "synthetic":"architectures/synthetic.json", "npu950dt_9582":"ArchDSL/NPU950DT_9582.json"}[self.path.rsplit("/",1)[-1]]
                )
                self.reply(200, validate(json.loads(source.read_text(encoding="utf-8"))))
            elif self.path in ("/", "/app.js", "/style.css", "/checks.js", "/data.js", "/layout.js"):
                name = "index.html" if self.path == "/" else self.path[1:]
                payload = (Path(__file__).parent / name).read_bytes()
                self.send_response(200)
                mime = {"index.html": "text/html", "app.js": "text/javascript", "style.css": "text/css", "checks.js": "text/javascript", "data.js": "text/javascript", "layout.js": "text/javascript"}[name]
                self.send_header("Content-Type", mime + "; charset=utf-8")
                self.send_header("Content-Length", str(len(payload)))
                self.send_header("Cache-Control", "no-store")
                self.send_header("X-Content-Type-Options", "nosniff")
                self.end_headers()
                self.wfile.write(payload)
            else:
                self.reply(404, {"error": "Not found"})
        except (ValueError, OSError, KeyError, TypeError) as error:
            self.reply(400, {"error": str(error)})

    def do_POST(self):
        if not self.trusted():
            self.reply(403, {"error": "Local origin required"})
            return
        try:
            if self.headers.get_content_type() != "application/json":
                raise ValueError("application/json required")
            length = int(self.headers.get("Content-Length", "0"))
            if not 0 < length <= 4 * 1024 * 1024:
                raise ValueError("Request must be between 1 byte and 4 MiB")
            raw = json.loads(self.rfile.read(length))
            if self.path == "/api/validate":
                self.reply(200, validate(raw["document"]))
            elif self.path == "/api/generate":
                self.reply(200, generate_candidate(raw["document"], raw["candidate"]))
            else:
                self.reply(404, {"error": "Not found"})
        except (ValueError, OSError, KeyError, TypeError) as error:
            self.reply(400, {"error": str(error)})


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8766)
    args = parser.parse_args()
    print(f"ArchSearch editor: http://127.0.0.1:{args.port}", flush=True)
    ThreadingHTTPServer(("127.0.0.1", args.port), Handler).serve_forever()
