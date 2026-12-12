# Fetches pinned Bedrock/Java block metadata and generates C++ vanilla data files.
# Supports --check and --update to discover newer upstream preview/snapshot versions.
import argparse
from datetime import date, datetime
import json
import os
from pathlib import Path
import re
import sys
import urllib.request

BEDROCK_PREVIEW_VERSION_URL = "https://raw.githubusercontent.com/Mojang/bedrock-samples/preview/version.json"
BEDROCK_BLOCKS_URL = "https://raw.githubusercontent.com/Mojang/bedrock-samples/{tag}/metadata/vanilladata_modules/mojang-blocks.json"
CHUNKER_JAVA_API_URL = "https://api.github.com/repos/HiveGamesOSS/Chunker/contents/cli/data/java"
CHUNKER_JAVA_RAW_URL = "https://raw.githubusercontent.com/HiveGamesOSS/Chunker/main/cli/data/java/{version}/{filename}"
VERSION_RE = re.compile(r"^\d+(?:\.\d+)+$")
METADATA_KEYS = ("bedrock", "bedrock_tag", "java", "java_definitions")


def fetch_bytes(url: str) -> bytes:
    headers = {"User-Agent": "nbt-to-mcstructure"}
    if url.startswith("https://api.github.com/"):
        token = os.environ.get("GITHUB_TOKEN") or os.environ.get("GH_TOKEN")
        if token:
            headers["Authorization"] = f"Bearer {token}"
    req = urllib.request.Request(url, headers=headers)
    with urllib.request.urlopen(req) as resp:
        return resp.read()


def fetch_json(url: str):
    return json.loads(fetch_bytes(url).decode("utf-8"))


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


def discover_latest_versions() -> dict[str, str]:
    bedrock_latest = fetch_json(BEDROCK_PREVIEW_VERSION_URL)["latest"]
    bedrock_version = bedrock_latest["version"]
    bedrock_tag = f"v{bedrock_version}-preview"
    bedrock_date = datetime.strptime(bedrock_latest["date"], "%d-%m-%Y").date()
    bedrock_major = major_version(bedrock_version)

    entries = fetch_json(CHUNKER_JAVA_API_URL)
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
    for ver in java_versions[selected_idx:]:
        blocks = fetch_json(CHUNKER_JAVA_RAW_URL.format(version=ver, filename="blocks.json"))
        if extract_known_types(blocks):
            selected_defs = ver
            break

    if selected_defs is None:
        raise ValueError(f"No Chunker Java blocks.json with definition.type found <= {selected_java}")

    return {
        "bedrock": bedrock_version,
        "bedrock_tag": bedrock_tag,
        "java": selected_java,
        "java_definitions": selected_defs,
    }


def ensure_data_files(versions: dict[str, str], data_dir: Path) -> tuple[dict, dict, dict[str, str]]:
    bedrock_path = data_dir / "bedrock-blocks.json"
    java_path = data_dir / "java-blocks.json"
    defs_path = data_dir / "java-definitions.json"
    stamp_path = data_dir / ".versions-stamp.json"

    if (
        stamp_path.exists()
        and bedrock_path.exists()
        and java_path.exists()
        and defs_path.exists()
        and json.loads(stamp_path.read_text(encoding="utf-8")) == versions
    ):
        bedrock_data = json.loads(bedrock_path.read_text(encoding="utf-8"))
        java_data = json.loads(java_path.read_text(encoding="utf-8"))
        known_types = json.loads(defs_path.read_text(encoding="utf-8"))
        return bedrock_data, java_data, known_types

    data_dir.mkdir(parents=True, exist_ok=True)

    bedrock_bytes = fetch_bytes(BEDROCK_BLOCKS_URL.format(tag=versions["bedrock_tag"]))
    bedrock_path.write_bytes(bedrock_bytes)
    bedrock_data = json.loads(bedrock_bytes.decode("utf-8"))

    java_bytes = fetch_bytes(CHUNKER_JAVA_RAW_URL.format(version=versions["java"], filename="blocks.json"))
    java_path.write_bytes(java_bytes)
    java_data = json.loads(java_bytes.decode("utf-8"))

    if versions["java_definitions"] == versions["java"]:
        known_types = extract_known_types(java_data)
    else:
        defs_blocks = fetch_json(
            CHUNKER_JAVA_RAW_URL.format(version=versions["java_definitions"], filename="blocks.json")
        )
        known_types = extract_known_types(defs_blocks)

    defs_path.write_text(json.dumps(known_types, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    stamp_path.write_text(json.dumps(versions, indent=2) + "\n", encoding="utf-8", newline="\n")
    return bedrock_data, java_data, known_types


def write_if_changed(path: Path, content: str) -> bool:
    if path.exists() and path.read_text(encoding="utf-8") == content:
        return False
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8", newline="\n")
    return True


def update_versions_json(path: Path, versions: dict[str, str]) -> None:
    data = json.loads(path.read_text(encoding="utf-8")) if path.exists() else {}
    data["blocksJ2B"] = versions["bedrock"]
    for key in METADATA_KEYS:
        data[key] = versions[key]
    path.write_text(json.dumps(data, indent=2), encoding="utf-8", newline="\n")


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
        latest = discover_latest_versions()
        print(f"Current: {json.dumps(current)}")
        print(f"Latest:  {json.dumps(latest)}")
        if current == latest:
            print("Up to date.")
            return
        print("Update available.")
        sys.exit(1)

    if args.update:
        versions = discover_latest_versions()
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
                versions = discover_latest_versions()
                print(
                    f"Legacy {versions_file.name} missing metadata keys; "
                    f"resolved versions: {json.dumps(versions)}"
                )

    bedrock_data, java_data, known_types = ensure_data_files(versions, args.data_dir)

    resolved_java = {
        block_id: resolve_java_block_type_py(block_id, block, known_types)
        for block_id, block in java_data.items()
    }

    out_dir = args.generated_dir / "Data"
    bedrock_count = generate_vanilla_data_h(bedrock_data, out_dir / "VanillaData.h")
    generate_java_block_types(
        known_types,
        versions["java_definitions"],
        out_dir / "JavaBlockTypes.h",
        out_dir / "JavaBlockTypes.cpp",
    )

    print(f"Generated VanillaData.h ({bedrock_count} Bedrock {versions['bedrock']} blocks)")
    print(
        f"Generated JavaBlockTypes.h and JavaBlockTypes.cpp "
        f"({len(known_types)} known {versions['java_definitions']} types)"
    )
    print(
        f"Verified all {len(resolved_java)} Java {versions['java']} blocks resolve to exact types "
        f"({len(set(resolved_java.values()))} distinct types)"
    )


if __name__ == "__main__":
    main()
