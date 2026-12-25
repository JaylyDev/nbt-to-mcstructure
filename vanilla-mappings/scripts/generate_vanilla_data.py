# Fetches pinned Bedrock/Java block metadata and generates C++ vanilla data files.
# Supports --check and --update to discover newer upstream preview/snapshot versions.
from __future__ import annotations

import argparse
from datetime import date, datetime
import hashlib
import json
import os
from pathlib import Path
import re
import sys
import threading

BEDROCK_PREVIEW_VERSION_URL = "https://raw.githubusercontent.com/Mojang/bedrock-samples/preview/version.json"
BEDROCK_BLOCKS_URL = "https://raw.githubusercontent.com/Mojang/bedrock-samples/{tag}/metadata/vanilladata_modules/mojang-blocks.json"
CHUNKER_JAVA_API_URL = "https://api.github.com/repos/HiveGamesOSS/Chunker/contents/cli/data/java"
CHUNKER_JAVA_RAW_URL = "https://raw.githubusercontent.com/HiveGamesOSS/Chunker/main/cli/data/java/{version}/{filename}"
VERSION_RE = re.compile(r"^\d+(?:\.\d+)+$")
METADATA_KEYS = ("bedrock", "bedrock_tag", "java", "java_definitions")
DATA_FILENAMES = ("bedrock-blocks.json", "java-blocks.json", "java-definitions.json")
GENERATED_FILENAMES = ("VanillaData.h", "JavaBlockTypes.h", "JavaBlockTypes.cpp")
COUNT_KEYS = ("bedrock_count", "known_types_count", "java_count", "distinct_types_count")
HTTP_TIMEOUT_SECONDS = 30
HTTP_MAX_RETRIES = 3
HTTP_MAX_REDIRECTS = 5
RETRYABLE_STATUS_CODES = {429, 500, 502, 503, 504}
REDIRECT_STATUS_CODES = {301, 302, 303, 307, 308}

_thread_local = threading.local()


def _get_connection(scheme: str, host: str, port: int, timeout: float) -> http.client.HTTPConnection:
    import http.client

    conns = getattr(_thread_local, "conns", None)
    if conns is None:
        conns = {}
        _thread_local.conns = conns
    key = (scheme, host, port)
    conn = conns.get(key)
    if conn is None or conn.timeout != timeout:
        if conn is not None:
            conn.close()
        cls = http.client.HTTPSConnection if scheme == "https" else http.client.HTTPConnection
        conn = cls(host, port, timeout=timeout)
        conns[key] = conn
    return conn


def _drop_connection(scheme: str, host: str, port: int) -> None:
    conns = getattr(_thread_local, "conns", None)
    if conns is None:
        return
    conn = conns.pop((scheme, host, port), None)
    if conn is not None:
        conn.close()


def _parse_retry_after(value: str | None, default: float) -> float:
    if not value:
        return default
    try:
        delay = float(value.strip())
    except ValueError:
        return default
    return max(0.0, delay)


def _request_once(url: str, timeout: float) -> tuple[int, str | None, str | None, bytes, str]:
    import http.client
    from urllib.parse import urljoin, urlsplit

    current_url = url
    for redirects in range(HTTP_MAX_REDIRECTS + 1):
        parsed = urlsplit(current_url)
        if parsed.scheme not in ("http", "https") or not parsed.hostname:
            raise ValueError(f"Unsupported URL: {current_url}")
        port = parsed.port or (443 if parsed.scheme == "https" else 80)
        path = parsed.path or "/"
        if parsed.query:
            path = f"{path}?{parsed.query}"

        headers = {
            "User-Agent": "nbt-to-mcstructure",
            "Accept-Encoding": "gzip",
            "Connection": "keep-alive",
        }
        if current_url.startswith("https://api.github.com/"):
            token = os.environ.get("GITHUB_TOKEN") or os.environ.get("GH_TOKEN")
            if token:
                headers["Authorization"] = f"Bearer {token}"

        # Retry once on a fresh socket if a reused keep-alive connection was closed by the peer.
        stale_retried = False
        while True:
            conn = _get_connection(parsed.scheme, parsed.hostname, port, timeout)
            reused = conn.sock is not None
            try:
                conn.request("GET", path, headers=headers)
                resp = conn.getresponse()
                break
            except (
                http.client.RemoteDisconnected,
                http.client.BadStatusLine,
                http.client.ResponseNotReady,
                ConnectionError,
            ):
                _drop_connection(parsed.scheme, parsed.hostname, port)
                if reused and not stale_retried:
                    stale_retried = True
                    continue
                raise
            except BaseException:
                _drop_connection(parsed.scheme, parsed.hostname, port)
                raise

        status = resp.status
        location = resp.getheader("Location")
        content_encoding = resp.getheader("Content-Encoding")
        retry_after = resp.getheader("Retry-After")
        try:
            body = resp.read()
        except BaseException:
            _drop_connection(parsed.scheme, parsed.hostname, port)
            raise
        if resp.will_close:
            _drop_connection(parsed.scheme, parsed.hostname, port)

        if status in REDIRECT_STATUS_CODES:
            if not location:
                raise ValueError(f"Redirect {status} missing Location header for {current_url}")
            if redirects >= HTTP_MAX_REDIRECTS:
                raise ValueError(f"Too many redirects fetching {url}")
            current_url = urljoin(current_url, location)
            continue

        return status, content_encoding, retry_after, body, current_url

    raise ValueError(f"Too many redirects fetching {url}")


def fetch_bytes(
    url: str,
    timeout: float = HTTP_TIMEOUT_SECONDS,
    max_retries: int = HTTP_MAX_RETRIES,
) -> bytes:
    import gzip
    import http.client
    import time
    import zlib

    last_error: Exception | None = None
    for attempt in range(max_retries):
        backoff = 0.5 * (2 ** attempt)
        try:
            status, content_encoding, retry_after, body, final_url = _request_once(url, timeout)
            if 200 <= status < 300:
                encodings = (
                    {part.strip().lower() for part in content_encoding.split(",")}
                    if content_encoding
                    else set()
                )
                if "gzip" in encodings:
                    body = gzip.decompress(body)
                return body
            if status in RETRYABLE_STATUS_CODES:
                last_error = RuntimeError(f"HTTP {status} fetching {final_url}")
                delay = _parse_retry_after(retry_after, backoff)
            else:
                raise RuntimeError(f"HTTP {status} fetching {final_url}")
        except (
            TimeoutError,
            OSError,
            http.client.IncompleteRead,
            http.client.RemoteDisconnected,
            http.client.BadStatusLine,
            http.client.ResponseNotReady,
            EOFError,
            gzip.BadGzipFile,
            zlib.error,
        ) as exc:
            last_error = exc
            delay = backoff

        if attempt + 1 < max_retries:
            time.sleep(delay)

    assert last_error is not None
    raise last_error


def fetch_json(url: str):
    return json.loads(fetch_bytes(url))


def atomic_write_bytes(path: Path, data: bytes) -> None:
    import tempfile

    path.parent.mkdir(parents=True, exist_ok=True)
    fd, tmp_name = tempfile.mkstemp(dir=path.parent, prefix=f".{path.name}.", suffix=".tmp")
    try:
        with os.fdopen(fd, "wb") as handle:
            handle.write(data)
        os.replace(tmp_name, path)
    except BaseException:
        if os.path.exists(tmp_name):
            os.unlink(tmp_name)
        raise


def parse_version(version: str) -> tuple[int, ...]:
    return tuple(int(part) for part in version.split("."))


# Strip leading "1." so legacy 1.21.x and 2026+ year-based 26.x/1.27.x majors compare directly.
def major_version(version: str) -> int:
    parts = parse_version(version)
    return parts[1] if parts[0] == 1 and len(parts) > 1 else parts[0]


def extract_known_types(java_blocks: dict) -> dict[str, str]:
    return {
        block_id: block["definition"]["type"]
        for block_id, block in java_blocks.items()
        if isinstance(block.get("definition"), dict) and block["definition"].get("type")
    }


def discover_latest_versions() -> tuple[dict[str, str], dict[str, bytes]]:
    from concurrent.futures import ThreadPoolExecutor

    with ThreadPoolExecutor(max_workers=2) as executor:
        bedrock_future = executor.submit(fetch_bytes, BEDROCK_PREVIEW_VERSION_URL)
        java_api_future = executor.submit(fetch_bytes, CHUNKER_JAVA_API_URL)
        bedrock_latest = json.loads(bedrock_future.result())["latest"]
        entries = json.loads(java_api_future.result())

    bedrock_version = bedrock_latest["version"]
    bedrock_tag = f"v{bedrock_version}-preview"
    bedrock_date = datetime.strptime(bedrock_latest["date"], "%d-%m-%Y").date()
    bedrock_major = major_version(bedrock_version)

    java_versions = sorted(
        (entry["name"] for entry in entries if entry["type"] == "dir" and VERSION_RE.match(entry["name"])),
        key=parse_version,
        reverse=True,
    )

    selected_idx = None
    for idx, ver in enumerate(java_versions):
        if major_version(ver) > bedrock_major:
            continue
        java_meta = fetch_json(CHUNKER_JAVA_RAW_URL.format(version=ver, filename="version.json"))
        java_date = date.fromisoformat(java_meta["build_time"][:10])
        if java_date <= bedrock_date:
            selected_idx = idx
            break

    if selected_idx is None:
        raise ValueError(f"No Chunker Java version found <= Bedrock {bedrock_version} ({bedrock_date})")

    selected_java = java_versions[selected_idx]
    selected_defs = None
    prefetched_blocks: dict[str, bytes] = {}
    for ver in java_versions[selected_idx:]:
        raw = fetch_bytes(CHUNKER_JAVA_RAW_URL.format(version=ver, filename="blocks.json"))
        if ver == selected_java:
            prefetched_blocks[ver] = raw
        # Skip full JSON parse for snapshots that do not contain block definitions.
        if b'"definition"' not in raw:
            continue
        blocks = json.loads(raw)
        if extract_known_types(blocks):
            selected_defs = ver
            prefetched_blocks[ver] = raw
            break

    if selected_defs is None:
        raise ValueError(f"No Chunker Java blocks.json with definition.type found <= {selected_java}")

    return (
        {
            "bedrock": bedrock_version,
            "bedrock_tag": bedrock_tag,
            "java": selected_java,
            "java_definitions": selected_defs,
        },
        prefetched_blocks,
    )


def ensure_data_files(
    versions: dict[str, str],
    data_dir: Path,
    prefetched_java_blocks: dict[str, bytes] | None = None,
) -> tuple[dict, dict, dict[str, str]]:
    bedrock_path = data_dir / "bedrock-blocks.json"
    java_path = data_dir / "java-blocks.json"
    defs_path = data_dir / "java-definitions.json"
    stamp_path = data_dir / ".versions-stamp.json"

    if stamp_path.exists() and all((data_dir / name).exists() for name in DATA_FILENAMES):
        try:
            stamp_matches = json.loads(stamp_path.read_bytes()) == versions
        except (OSError, json.JSONDecodeError):
            stamp_matches = False
        if stamp_matches:
            bedrock_data = json.loads(bedrock_path.read_bytes())
            java_data = json.loads(java_path.read_bytes())
            known_types = json.loads(defs_path.read_bytes())
            return bedrock_data, java_data, known_types

    prefetched = prefetched_java_blocks or {}
    bedrock_url = BEDROCK_BLOCKS_URL.format(tag=versions["bedrock_tag"])
    java_url = CHUNKER_JAVA_RAW_URL.format(version=versions["java"], filename="blocks.json")
    need_separate_defs = versions["java_definitions"] != versions["java"]
    defs_url = CHUNKER_JAVA_RAW_URL.format(version=versions["java_definitions"], filename="blocks.json")

    from concurrent.futures import ThreadPoolExecutor

    with ThreadPoolExecutor(max_workers=3) as executor:
        bedrock_future = executor.submit(fetch_bytes, bedrock_url)
        java_future = (
            None
            if versions["java"] in prefetched
            else executor.submit(fetch_bytes, java_url)
        )
        defs_future = (
            executor.submit(fetch_bytes, defs_url)
            if need_separate_defs and versions["java_definitions"] not in prefetched
            else None
        )
        bedrock_bytes = bedrock_future.result()
        java_bytes = prefetched[versions["java"]] if java_future is None else java_future.result()
        if not need_separate_defs:
            defs_bytes = None
        elif defs_future is None:
            defs_bytes = prefetched[versions["java_definitions"]]
        else:
            defs_bytes = defs_future.result()

    # Validate all downloaded JSON payloads before writing any files to disk.
    bedrock_data = json.loads(bedrock_bytes)
    java_data = json.loads(java_bytes)
    if defs_bytes is None:
        known_types = extract_known_types(java_data)
    else:
        known_types = extract_known_types(json.loads(defs_bytes))

    data_dir.mkdir(parents=True, exist_ok=True)
    atomic_write_bytes(bedrock_path, bedrock_bytes)
    atomic_write_bytes(java_path, java_bytes)
    atomic_write_bytes(defs_path, (json.dumps(known_types, indent=2, sort_keys=True) + "\n").encode("utf-8"))
    atomic_write_bytes(stamp_path, (json.dumps(versions, indent=2) + "\n").encode("utf-8"))
    return bedrock_data, java_data, known_types


def input_file_stats(data_dir: Path) -> dict[str, dict[str, int]]:
    stats: dict[str, dict[str, int]] = {}
    for name in DATA_FILENAMES:
        st = (data_dir / name).stat()
        stats[name] = {"size": st.st_size, "mtime_ns": st.st_mtime_ns}
    return stats


def try_warm_cache(
    versions: dict[str, str],
    data_dir: Path,
    out_dir: Path,
    script_sha256: str,
) -> dict[str, int] | None:
    stamp_path = data_dir / ".versions-stamp.json"
    cache_meta_path = data_dir / ".cache-meta.json"
    if not (
        stamp_path.exists()
        and cache_meta_path.exists()
        and all((data_dir / name).exists() for name in DATA_FILENAMES)
        and all((out_dir / name).exists() for name in GENERATED_FILENAMES)
    ):
        return None
    try:
        if json.loads(stamp_path.read_bytes()) != versions:
            return None
        meta = json.loads(cache_meta_path.read_bytes())
    except (OSError, json.JSONDecodeError):
        return None
    if (
        meta.get("versions") != versions
        or meta.get("script_sha256") != script_sha256
        or meta.get("inputs") != input_file_stats(data_dir)
    ):
        return None
    counts = meta.get("counts")
    if not isinstance(counts, dict) or not all(isinstance(counts.get(k), int) for k in COUNT_KEYS):
        return None
    return counts


def print_summary(versions: dict[str, str], counts: dict[str, int]) -> None:
    print(f"Generated VanillaData.h ({counts['bedrock_count']} Bedrock {versions['bedrock']} blocks)")
    print(
        f"Generated JavaBlockTypes.h and JavaBlockTypes.cpp "
        f"({counts['known_types_count']} known {versions['java_definitions']} types)"
    )
    print(
        f"Verified all {counts['java_count']} Java {versions['java']} blocks resolve to exact types "
        f"({counts['distinct_types_count']} distinct types)"
    )


def write_if_changed(path: Path, content: str) -> bool:
    encoded = content.encode("utf-8")
    if path.exists() and path.stat().st_size == len(encoded) and path.read_bytes() == encoded:
        return False
    atomic_write_bytes(path, encoded)
    return True


def update_versions_json(path: Path, versions: dict[str, str]) -> None:
    data = json.loads(path.read_text(encoding="utf-8")) if path.exists() else {}
    data["blocksJ2B"] = versions["bedrock"]
    for key in METADATA_KEYS:
        data[key] = versions[key]
    atomic_write_bytes(path, json.dumps(data, indent=2).encode("utf-8"))


def cpp_escape(value: str) -> str:
    return value.replace("\\", "\\\\").replace('"', '\\"')


def resolve_java_block_type_py(block_id: str, block: dict, known_types: dict[str, str]) -> str:
    definition = block.get("definition")
    if isinstance(definition, dict) and definition.get("type"):
        return definition["type"]
    if block_id in known_types:
        return known_types[block_id]

    exact_map = {
        "minecraft:brittle_ice": "minecraft:brittle_ice",
        "minecraft:ice_crystal": "minecraft:ice_crystal",
        "minecraft:icicle": "minecraft:icicle",
        "minecraft:shelf_mushroom": "minecraft:shelf_mushroom",
    }
    if block_id in exact_map:
        return exact_map[block_id]

    if block_id.startswith("minecraft:potted_"):
        return "minecraft:flower_pot"

    suffix_rules = [
        ("_wall_hanging_sign", "minecraft:wall_hanging_sign"),
        ("_hanging_sign", "minecraft:ceiling_hanging_sign"),
        ("_wall_sign", "minecraft:wall_sign"),
        ("_sign", "minecraft:standing_sign"),
        ("_slab", "minecraft:slab"),
        ("_stairs", "minecraft:stair"),
        ("_wall", "minecraft:wall"),
        ("_leaves", "minecraft:tinted_particle_leaves"),
        ("_button", "minecraft:button"),
        ("_door", "minecraft:door"),
        ("_fence_gate", "minecraft:fence_gate"),
        ("_fence", "minecraft:fence"),
        ("_pressure_plate", "minecraft:pressure_plate"),
        ("_sapling", "minecraft:sapling"),
        ("_shelf", "minecraft:shelf"),
        ("_trapdoor", "minecraft:trapdoor"),
        ("_bed", "minecraft:bed"),
    ]
    for suffix, block_type in suffix_rules:
        if block_id.endswith(suffix):
            return block_type

    props = block.get("properties") or {}
    if "axis" in props and (
        block_id.endswith("_log") or block_id.endswith("_wood") or block_id.endswith("_pillar")
    ):
        return "minecraft:rotated_pillar"

    if not props:
        return "minecraft:block"

    raise ValueError(f"Unable to resolve Java block type for {block_id} (props={list(props.keys())})")


def generate_vanilla_data_h(bedrock_data: dict, out_path: Path) -> int:
    prop_map = {p["name"]: p for p in bedrock_data["block_properties"]}
    lines = [
        "// Auto-generated by scripts/generate_vanilla_data.py from bedrock-blocks.json.",
        "// Do not edit manually.",
        "#pragma once",
        "",
        "#include <string>",
        '#include "Data/Schema.h"',
        '#include "Types/IntRange.h"',
        "",
        "struct EmptyStates {",
        "    BedrockProperties toProperties() const { return {}; }",
        "};",
        "",
    ]

    for item in bedrock_data["data_items"]:
        short_name = item["name"].removeprefix("minecraft:")
        struct_name = "".join(part.capitalize() for part in short_name.split("_")) + "States"
        item_props = item.get("properties", [])
        lines.append(f"struct {struct_name} {{")

        to_props_entries = []
        for prop_ref in item_props:
            orig_name = prop_ref["name"]
            meta = prop_map[orig_name]
            field_name = orig_name.replace(":", "_")
            prop_type = meta["type"]
            values = meta["values"]

            if prop_type == "bool":
                lines.append(f"    bool {field_name} = false;")
                to_props_entries.append(f'{{"{cpp_escape(orig_name)}", {field_name}}}')
            elif prop_type == "int":
                int_vals = sorted(int(v["value"]) for v in values)
                min_v, max_v = int_vals[0], int_vals[-1]
                if int_vals != list(range(min_v, max_v + 1)):
                    raise ValueError(f"Non-contiguous int property {orig_name}: {int_vals}")
                lines.append(f"    IntRange<{min_v}, {max_v}> {field_name}{{}};")
                to_props_entries.append(f'{{"{cpp_escape(orig_name)}", {field_name}.value()}}')
            elif prop_type == "string":
                first_val = str(values[0]["value"])
                lines.append(f'    std::string {field_name} = "{cpp_escape(first_val)}";')
                to_props_entries.append(f'{{"{cpp_escape(orig_name)}", {field_name}}}')
            else:
                raise ValueError(f"Unsupported property type {prop_type} for {orig_name}")

        if not to_props_entries:
            lines.append("    BedrockProperties toProperties() const { return {}; }")
        else:
            joined = ", ".join(to_props_entries)
            lines.append(f"    BedrockProperties toProperties() const {{ return {{{joined}}}; }}")
        lines.append("};")
        lines.append("")

    write_if_changed(out_path, "\n".join(lines))
    return len(bedrock_data["data_items"])


def generate_java_block_types(
    known_types: dict[str, str],
    definitions_version: str,
    header_path: Path,
    source_path: Path,
) -> None:
    header_lines = [
        f"// Auto-generated by scripts/generate_vanilla_data.py from Chunker {definitions_version} block definitions.",
        "// Do not edit manually.",
        "#pragma once",
        "",
        "#include <string>",
        "#include <unordered_map>",
        '#include "Data/Schema.h"',
        "",
        "const std::unordered_map<std::string, std::string>& getKnownJavaBlockTypes();",
        "std::string resolveJavaBlockType(const std::string& blockId, const JavaBlock& block);",
        "",
    ]
    write_if_changed(header_path, "\n".join(header_lines))

    lines = [
        f"// Auto-generated by scripts/generate_vanilla_data.py from Chunker {definitions_version} block definitions.",
        "// Do not edit manually.",
        '#include "Data/JavaBlockTypes.h"',
        "",
        "#include <stdexcept>",
        "",
        "const std::unordered_map<std::string, std::string>& getKnownJavaBlockTypes() {",
        "    static const std::unordered_map<std::string, std::string> kKnownTypes = {",
    ]

    for block_id in sorted(known_types):
        lines.append(f'        {{"{cpp_escape(block_id)}", "{cpp_escape(known_types[block_id])}"}},')

    lines.extend([
        "    };",
        "    return kKnownTypes;",
        "}",
        "",
        "std::string resolveJavaBlockType(const std::string& blockId, const JavaBlock& block) {",
        "    if (block.definition.has_value() && !block.definition->type.empty()) {",
        "        return block.definition->type;",
        "    }",
        "    const auto& known = getKnownJavaBlockTypes();",
        "    if (auto it = known.find(blockId); it != known.end()) {",
        "        return it->second;",
        "    }",
        '    if (blockId == "minecraft:brittle_ice") return "minecraft:brittle_ice";',
        '    if (blockId == "minecraft:ice_crystal") return "minecraft:ice_crystal";',
        '    if (blockId == "minecraft:icicle") return "minecraft:icicle";',
        '    if (blockId == "minecraft:shelf_mushroom") return "minecraft:shelf_mushroom";',
        '    if (blockId.starts_with("minecraft:potted_")) return "minecraft:flower_pot";',
        '    if (blockId.ends_with("_wall_hanging_sign")) return "minecraft:wall_hanging_sign";',
        '    if (blockId.ends_with("_hanging_sign")) return "minecraft:ceiling_hanging_sign";',
        '    if (blockId.ends_with("_wall_sign")) return "minecraft:wall_sign";',
        '    if (blockId.ends_with("_sign")) return "minecraft:standing_sign";',
        '    if (blockId.ends_with("_slab")) return "minecraft:slab";',
        '    if (blockId.ends_with("_stairs")) return "minecraft:stair";',
        '    if (blockId.ends_with("_wall")) return "minecraft:wall";',
        '    if (blockId.ends_with("_leaves")) return "minecraft:tinted_particle_leaves";',
        '    if (blockId.ends_with("_button")) return "minecraft:button";',
        '    if (blockId.ends_with("_door")) return "minecraft:door";',
        '    if (blockId.ends_with("_fence_gate")) return "minecraft:fence_gate";',
        '    if (blockId.ends_with("_fence")) return "minecraft:fence";',
        '    if (blockId.ends_with("_pressure_plate")) return "minecraft:pressure_plate";',
        '    if (blockId.ends_with("_sapling")) return "minecraft:sapling";',
        '    if (blockId.ends_with("_shelf")) return "minecraft:shelf";',
        '    if (blockId.ends_with("_trapdoor")) return "minecraft:trapdoor";',
        '    if (blockId.ends_with("_bed")) return "minecraft:bed";',
        '    if (block.properties.contains("axis") &&',
        '        (blockId.ends_with("_log") || blockId.ends_with("_wood") || blockId.ends_with("_pillar"))) {',
        '        return "minecraft:rotated_pillar";',
        "    }",
        "    if (block.properties.empty()) {",
        '        return "minecraft:block";',
        "    }",
        '    throw std::runtime_error("Cannot resolve Java block type for: " + blockId);',
        "}",
        "",
    ])

    write_if_changed(source_path, "\n".join(lines))


def main() -> None:
    root = Path(__file__).resolve().parent.parent
    repo_root = root.parent
    default_versions_file = repo_root / "cli" / "data" / "versions.json"
    default_regolith_versions_file = repo_root / "nbt-to-mcstructure" / "versions.json"

    parser = argparse.ArgumentParser()
    parser.add_argument("--data-dir", type=Path, default=root / "out" / "data")
    parser.add_argument("--generated-dir", type=Path, default=root / "out" / "generated")
    parser.add_argument("--versions-file", type=Path, default=None)
    parser.add_argument("--regolith-versions-file", type=Path, default=None)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--update", action="store_true")
    parser.add_argument("--no-generate", action="store_true")
    args = parser.parse_args()

    versions_file = args.versions_file or default_versions_file
    if args.regolith_versions_file is not None:
        regolith_versions_file = args.regolith_versions_file
    elif args.versions_file is None:
        regolith_versions_file = default_regolith_versions_file
    else:
        regolith_versions_file = None

    if args.check:
        raw = json.loads(versions_file.read_text(encoding="utf-8")) if versions_file.exists() else {}
        current = {key: raw[key] for key in METADATA_KEYS if key in raw}
        latest, _ = discover_latest_versions()
        print(f"Current: {json.dumps(current)}")
        print(f"Latest:  {json.dumps(latest)}")
        if current == latest:
            print("Up to date.")
            return
        print("Update available.")
        sys.exit(1)

    prefetched_java_blocks: dict[str, bytes] | None = None
    if args.update:
        versions, prefetched_java_blocks = discover_latest_versions()
        update_versions_json(versions_file, versions)
        print(f"Updated {versions_file}: {json.dumps(versions)}")
        if regolith_versions_file is not None:
            update_versions_json(regolith_versions_file, versions)
            print(f"Updated {regolith_versions_file}: {json.dumps(versions)}")
        if args.no_generate:
            return
    else:
        raw = json.loads(versions_file.read_text(encoding="utf-8")) if versions_file.exists() else {}
        if all(key in raw for key in METADATA_KEYS):
            versions = {key: raw[key] for key in METADATA_KEYS}
        else:
            stamp_path = args.data_dir / ".versions-stamp.json"
            stamp = json.loads(stamp_path.read_text(encoding="utf-8")) if stamp_path.exists() else {}
            if all(key in stamp for key in METADATA_KEYS):
                versions = {key: stamp[key] for key in METADATA_KEYS}
            else:
                versions, prefetched_java_blocks = discover_latest_versions()
                print(
                    f"Legacy {versions_file.name} missing metadata keys; "
                    f"resolved versions: {json.dumps(versions)}"
                )

    out_dir = args.generated_dir / "Data"
    script_sha256 = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    cached_counts = try_warm_cache(versions, args.data_dir, out_dir, script_sha256)
    if cached_counts is not None:
        print_summary(versions, cached_counts)
        return

    bedrock_data, java_data, known_types = ensure_data_files(versions, args.data_dir, prefetched_java_blocks)

    resolved_java = {
        block_id: resolve_java_block_type_py(block_id, block, known_types)
        for block_id, block in java_data.items()
    }

    bedrock_count = generate_vanilla_data_h(bedrock_data, out_dir / "VanillaData.h")
    generate_java_block_types(
        known_types,
        versions["java_definitions"],
        out_dir / "JavaBlockTypes.h",
        out_dir / "JavaBlockTypes.cpp",
    )

    counts = {
        "bedrock_count": bedrock_count,
        "known_types_count": len(known_types),
        "java_count": len(resolved_java),
        "distinct_types_count": len(set(resolved_java.values())),
    }
    cache_meta = {
        "versions": versions,
        "script_sha256": script_sha256,
        "inputs": input_file_stats(args.data_dir),
        "counts": counts,
    }
    atomic_write_bytes(
        args.data_dir / ".cache-meta.json",
        (json.dumps(cache_meta, indent=2) + "\n").encode("utf-8"),
    )
    print_summary(versions, counts)


if __name__ == "__main__":
    main()
