import gzip
import http.client
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import importlib.util
import json
from pathlib import Path
import socket
import sys
import threading
import time
from unittest import mock

import pytest

SCRIPT_PATH = Path(__file__).resolve().parents[2] / "vanilla-mappings" / "scripts" / "generate_vanilla_data.py"


def _load_script_module():
    spec = importlib.util.spec_from_file_location("generate_vanilla_data", SCRIPT_PATH)
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


gen = _load_script_module()

VERSIONS = {
    "bedrock": "1.0.0",
    "bedrock_tag": "v1.0.0",
    "java": "26.4",
    "java_definitions": "26.2",
}
SAMPLE_BEDROCK = {"block_properties": [], "data_items": [{"name": "minecraft:stone", "properties": []}]}
SAMPLE_JAVA = {"minecraft:stone": {"properties": {}}}
SAMPLE_DEFS = {"minecraft:stone": {"definition": {"type": "minecraft:block"}}}


def _start_http_server(state: dict):
    class Handler(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def log_message(self, format, *args):
            pass

        def _send(self, code: int, body: bytes, headers: dict[str, str] | None = None):
            try:
                self.send_response(code)
                self.send_header("Content-Length", str(len(body)))
                if headers:
                    for key, value in headers.items():
                        self.send_header(key, value)
                self.end_headers()
                if body:
                    self.wfile.write(body)
            except ConnectionError:
                pass

        def do_GET(self):
            with state["lock"]:
                state["requests"].append((self.path, self.headers.get("Accept-Encoding")))
                count = state["hits"].get(self.path, 0) + 1
                state["hits"][self.path] = count

            if self.path == "/gzip":
                self._send(200, gzip.compress(state["gzip_raw"]), {"Content-Encoding": "gzip"})
            elif self.path == "/bad-gzip":
                self._send(200, gzip.compress(b'{"ok": true}')[:-4], {"Content-Encoding": "gzip"})
            elif self.path == "/slow":
                threading.Event().wait(1.5)
                self._send(200, b'{"late": true}')
            elif self.path == "/retry503":
                if count < 2:
                    self._send(503, b"busy", {"Retry-After": "0.01"})
                else:
                    self._send(200, b'{"recovered": true}')
            elif self.path == "/corrupt-json":
                self._send(200, b'{"broken": [1, 2,')
            elif self.path == "/bedrock":
                self._send(200, json.dumps(SAMPLE_BEDROCK).encode("utf-8"))
            elif self.path == "/java":
                self._send(200, json.dumps(SAMPLE_JAVA).encode("utf-8"))
            elif self.path == "/defs":
                self._send(200, json.dumps(SAMPLE_DEFS).encode("utf-8"))
            elif self.path == "/discover/bedrock_ver":
                self._send(200, json.dumps({"latest": {"version": "1.27.0.22", "date": "20-12-2026"}}).encode("utf-8"))
            elif self.path == "/discover/java_api":
                entries = [
                    {"name": "26.4", "type": "dir"},
                    {"name": "26.3", "type": "dir"},
                    {"name": "26.2", "type": "dir"},
                ]
                self._send(200, json.dumps(entries).encode("utf-8"))
            elif self.path == "/discover/java/26.4/version.json":
                self._send(200, json.dumps({"build_time": "2026-12-10T00:00:00Z"}).encode("utf-8"))
            elif self.path == "/discover/java/26.4/blocks.json":
                self._send(200, json.dumps(SAMPLE_JAVA).encode("utf-8"))
            elif self.path == "/discover/java/26.3/blocks.json":
                self._send(200, json.dumps({"minecraft:dirt": {"properties": {}}}).encode("utf-8"))
            elif self.path == "/discover/java/26.2/blocks.json":
                self._send(200, json.dumps(SAMPLE_DEFS).encode("utf-8"))
            else:
                self._send(404, b"not found")

    class Server(ThreadingHTTPServer):
        allow_reuse_address = True
        daemon_threads = True

    server = Server(("127.0.0.1", 0), Handler)
    thread = threading.Thread(target=server.serve_forever, daemon=True)
    thread.start()
    return server, f"http://127.0.0.1:{server.server_address[1]}"


def _start_raw_server(handler_fn):
    srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    srv.bind(("127.0.0.1", 0))
    srv.listen(8)
    srv.settimeout(0.1)
    stop = threading.Event()

    def serve():
        while not stop.is_set():
            try:
                conn, _ = srv.accept()
            except TimeoutError:
                continue
            except OSError:
                break
            threading.Thread(target=handler_fn, args=(conn,), daemon=True).start()

    threading.Thread(target=serve, daemon=True).start()
    return srv, srv.getsockname()[1], stop


@pytest.fixture
def mock_http():
    state = {
        "lock": threading.Lock(),
        "requests": [],
        "hits": {},
        "gzip_raw": json.dumps({"hello": "world", "items": list(range(100))}).encode("utf-8"),
    }
    server, base = _start_http_server(state)
    try:
        yield base, state
    finally:
        server.shutdown()
        server.server_close()


def _seed_cache(data_dir: Path, versions_file: Path) -> None:
    data_dir.mkdir(parents=True, exist_ok=True)
    (data_dir / "bedrock-blocks.json").write_bytes(json.dumps(SAMPLE_BEDROCK).encode("utf-8"))
    (data_dir / "java-blocks.json").write_bytes(json.dumps(SAMPLE_JAVA).encode("utf-8"))
    known_types = {"minecraft:stone": "minecraft:block"}
    (data_dir / "java-definitions.json").write_bytes(
        (json.dumps(known_types, indent=2, sort_keys=True) + "\n").encode("utf-8")
    )
    (data_dir / ".versions-stamp.json").write_bytes((json.dumps(VERSIONS, indent=2) + "\n").encode("utf-8"))
    versions_file.write_bytes(json.dumps(VERSIONS, indent=2).encode("utf-8"))


def _run_main(data_dir: Path, generated_dir: Path, versions_file: Path, capsys: pytest.CaptureFixture[str]) -> str:
    argv = [
        str(SCRIPT_PATH),
        "--data-dir",
        str(data_dir),
        "--generated-dir",
        str(generated_dir),
        "--versions-file",
        str(versions_file),
    ]
    with mock.patch.object(sys, "argv", argv):
        gen.main()
    return capsys.readouterr().out


def test_warm_cache_skips_parse_and_invalidates(tmp_path: Path, capsys: pytest.CaptureFixture[str]):
    data_dir = tmp_path / "data"
    generated_dir = tmp_path / "generated"
    versions_file = tmp_path / "versions.json"
    _seed_cache(data_dir, versions_file)

    first_out = _run_main(data_dir, generated_dir, versions_file, capsys)
    assert (data_dir / ".cache-meta.json").exists()

    with mock.patch.object(gen, "ensure_data_files", side_effect=AssertionError("should hit warm cache")):
        warm_out = _run_main(data_dir, generated_dir, versions_file, capsys)
    assert warm_out == first_out

    # Deleting a generated file must invalidate the warm cache and regenerate it.
    header_path = generated_dir / "Data" / "VanillaData.h"
    header_path.unlink()
    _run_main(data_dir, generated_dir, versions_file, capsys)
    assert header_path.exists()

    # Corrupt .cache-meta.json must fall back cleanly instead of raising.
    (data_dir / ".cache-meta.json").write_text("{invalid", encoding="utf-8")
    recovered_out = _run_main(data_dir, generated_dir, versions_file, capsys)
    assert recovered_out == first_out

    # Modifying input file content must invalidate the cache rather than trusting stale metadata.
    java_path = data_dir / "java-blocks.json"
    java_path.write_text("{corrupt", encoding="utf-8")
    with pytest.raises(json.JSONDecodeError):
        _run_main(data_dir, generated_dir, versions_file, capsys)


def test_gzip_and_corrupt_gzip(mock_http):
    base, state = mock_http
    payload = gen.fetch_bytes(f"{base}/gzip", timeout=5)
    assert payload == state["gzip_raw"]
    assert ("/gzip", "gzip") in state["requests"]

    with pytest.raises(EOFError):
        gen.fetch_bytes(f"{base}/bad-gzip", timeout=5, max_retries=1)


def test_retry_503_to_200(mock_http):
    base, state = mock_http
    body = gen.fetch_bytes(f"{base}/retry503", timeout=5, max_retries=3)
    assert body == b'{"recovered": true}'
    assert state["hits"]["/retry503"] == 2


def test_stalled_timeout_drops_socket(mock_http):
    base, _ = mock_http
    with mock.patch("time.sleep"):
        with pytest.raises(TimeoutError):
            gen.fetch_bytes(f"{base}/slow", timeout=0.15, max_retries=2)


def test_stale_keep_alive_retries_once():
    calls = {"n": 0}

    def handler(conn: socket.socket):
        try:
            if not conn.recv(4096):
                return
            calls["n"] += 1
            body = b'{"ok": 1}'
            conn.sendall(
                b"HTTP/1.1 200 OK\r\nContent-Length: " + str(len(body)).encode() + b"\r\n\r\n" + body
            )
            time.sleep(0.03)
        finally:
            conn.close()

    srv, port, stop = _start_raw_server(handler)
    try:
        results = []

        def run():
            results.append(gen.fetch_bytes(f"http://127.0.0.1:{port}/s1", timeout=2, max_retries=1))
            time.sleep(0.08)
            results.append(gen.fetch_bytes(f"http://127.0.0.1:{port}/s2", timeout=2, max_retries=1))

        thread = threading.Thread(target=run)
        thread.start()
        thread.join()
        assert results == [b'{"ok": 1}', b'{"ok": 1}']
        assert calls["n"] == 2
    finally:
        stop.set()
        srv.close()


def test_truncated_body_writes_no_files(mock_http, tmp_path: Path):
    base, _ = mock_http

    def handler(conn: socket.socket):
        try:
            conn.recv(4096)
            conn.sendall(b"HTTP/1.1 200 OK\r\nContent-Length: 1000\r\n\r\n" + b"{" + b"a" * 199)
        finally:
            conn.close()

    srv, port, stop = _start_raw_server(handler)
    try:
        data_dir = tmp_path / "data"
        with (
            mock.patch("time.sleep"),
            mock.patch.object(gen, "BEDROCK_BLOCKS_URL", f"http://127.0.0.1:{port}/{{tag}}"),
            mock.patch.object(gen, "CHUNKER_JAVA_RAW_URL", f"{base}/{{version}}"),
        ):
            with pytest.raises(http.client.IncompleteRead):
                gen.ensure_data_files(
                    {"bedrock": "1.0.0", "bedrock_tag": "b", "java": "java", "java_definitions": "defs"},
                    data_dir,
                )
        assert not data_dir.exists() or list(data_dir.iterdir()) == []
    finally:
        stop.set()
        srv.close()


def test_corrupt_json_writes_no_files(mock_http, tmp_path: Path):
    base, _ = mock_http
    data_dir = tmp_path / "data"
    with (
        mock.patch.object(gen, "BEDROCK_BLOCKS_URL", f"{base}/corrupt-json"),
        mock.patch.object(gen, "CHUNKER_JAVA_RAW_URL", f"{base}/{{version}}"),
    ):
        with pytest.raises(json.JSONDecodeError):
            gen.ensure_data_files(
                {"bedrock": "1.0.0", "bedrock_tag": "b", "java": "java", "java_definitions": "defs"},
                data_dir,
            )
    assert not data_dir.exists() or list(data_dir.iterdir()) == []


def test_atomic_write_cleans_temp_on_failure(tmp_path: Path):
    target = tmp_path / "out.json"
    target.write_bytes(b"ORIGINAL")
    with mock.patch.object(gen.os, "replace", side_effect=OSError("boom")):
        with pytest.raises(OSError, match="boom"):
            gen.atomic_write_bytes(target, b"NEW")
    assert [p.name for p in tmp_path.iterdir()] == ["out.json"]
    assert target.read_bytes() == b"ORIGINAL"


def test_discover_precheck_and_prefetch_reuse(mock_http, tmp_path: Path):
    base, state = mock_http
    orig_loads = json.loads
    parsed_inputs = []

    def spy_loads(data, *args, **kwargs):
        parsed_inputs.append(data)
        return orig_loads(data, *args, **kwargs)

    with (
        mock.patch.object(gen, "BEDROCK_PREVIEW_VERSION_URL", f"{base}/discover/bedrock_ver"),
        mock.patch.object(gen, "CHUNKER_JAVA_API_URL", f"{base}/discover/java_api"),
        mock.patch.object(gen, "CHUNKER_JAVA_RAW_URL", f"{base}/discover/java/{{version}}/{{filename}}"),
        mock.patch.object(gen, "BEDROCK_BLOCKS_URL", f"{base}/bedrock"),
        mock.patch.object(gen.json, "loads", side_effect=spy_loads),
    ):
        versions, prefetched = gen.discover_latest_versions()
        assert all(
            b"minecraft:dirt" not in (item if isinstance(item, bytes) else item.encode("utf-8"))
            for item in parsed_inputs
        )
        gen.ensure_data_files(versions, tmp_path / "data", prefetched)

    assert state["hits"]["/discover/java/26.4/blocks.json"] == 1
    assert state["hits"]["/discover/java/26.2/blocks.json"] == 1
    assert state["hits"]["/bedrock"] == 1
