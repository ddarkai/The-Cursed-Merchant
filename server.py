"""Local bridge between the browser and the merchant executable."""
import json
import os
import subprocess
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parent
COMMAND = ([str(ROOT / "merchant")] if os.getenv("MERCHANT_LOCAL") == "1"
           else ["docker", "run", "--rm", "--network=none", "cursed-merchant:web"])
FILES = {"index.html": "text/html", "style.css": "text/css",
         "script.js": "text/javascript", "tavern.png": "image/png",
         "back.svg": "image/svg+xml"}


class Handler(BaseHTTPRequestHandler):
    def send(self, code, body, mime="application/json"):
        self.send_response(code)
        self.send_header("Content-Type", mime)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        name = self.path.split("?")[0][1:] or "index.html"
        if name not in FILES:
            return self.send(404, b'{}')
        self.send(200, (ROOT / name).read_bytes(), FILES[name])

    def do_POST(self):
        if self.path != "/api":
            return self.send(404, b'{}')
        try:
            size = int(self.headers.get("Content-Length", 0))
            if not 0 < size <= 512 or self.headers.get_content_type() != "application/json":
                raise ValueError
            args = json.loads(self.rfile.read(size))
            if (not isinstance(args, list) or len(args) not in (3, 7)
                    or not all(isinstance(x, str) and x.isascii() and 0 < len(x) <= 12
                               and (x.isalnum() or x == "-") for x in args)):
                raise ValueError
            result = subprocess.run(COMMAND + ["--web"] + args, capture_output=True, timeout=15)
            if result.returncode == 1:
                raise ValueError
            if result.returncode:
                raise OSError
            self.send(200, result.stdout)
        except ValueError:
            self.send(400, b'{"error":"Check your numbers. The deck needs at least one card."}')
        except (OSError, subprocess.TimeoutExpired):
            self.send(503, b'{"error":"Check Docker Desktop and build cursed-merchant:web."}')


if __name__ == "__main__":
    print("Open http://127.0.0.1:8080", flush=True)
    ThreadingHTTPServer(("127.0.0.1", 8080), Handler).serve_forever()
