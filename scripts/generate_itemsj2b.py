# Generates Java-to-Bedrock item, enchantment, potion, instrument, stew, banner, and trim mappings.
# Validates output against cli/data/blockstates.json and optional live Java/BDS registry dumps.
import argparse
import json
from pathlib import Path
import sys
import urllib.request
import warnings

BEDROCK_SAMPLES_URL = "https://raw.githubusercontent.com/Mojang/bedrock-samples/{tag}/metadata/vanilladata_modules/{filename}"
CHUNKER_JAVA_ITEMS_URL = "https://raw.githubusercontent.com/HiveGamesOSS/Chunker/main/cli/data/java/{version}/items.json"

ENCHANTMENT_IDS = {
    "minecraft:protection": 0,
    "minecraft:fire_protection": 1,
    "minecraft:feather_falling": 2,
    "minecraft:blast_protection": 3,
    "minecraft:projectile_protection": 4,
    "minecraft:thorns": 5,
    "minecraft:respiration": 6,
    "minecraft:depth_strider": 7,
    "minecraft:aqua_affinity": 8,
    "minecraft:sharpness": 9,
    "minecraft:smite": 10,
    "minecraft:bane_of_arthropods": 11,
    "minecraft:knockback": 12,
    "minecraft:fire_aspect": 13,
    "minecraft:looting": 14,
    "minecraft:efficiency": 15,
    "minecraft:silk_touch": 16,
    "minecraft:unbreaking": 17,
    "minecraft:fortune": 18,
    "minecraft:power": 19,
    "minecraft:punch": 20,
    "minecraft:flame": 21,
    "minecraft:infinity": 22,
    "minecraft:luck_of_the_sea": 23,
    "minecraft:lure": 24,
    "minecraft:frost_walker": 25,
    "minecraft:mending": 26,
    "minecraft:binding_curse": 27,
    "minecraft:vanishing_curse": 28,
    "minecraft:impaling": 29,
    "minecraft:riptide": 30,
    "minecraft:loyalty": 31,
    "minecraft:channeling": 32,
    "minecraft:multishot": 33,
    "minecraft:piercing": 34,
    "minecraft:quick_charge": 35,
    "minecraft:soul_speed": 36,
    "minecraft:swift_sneak": 37,
    "minecraft:wind_burst": 38,
    "minecraft:density": 39,
    "minecraft:breach": 40,
    "minecraft:lunge": 41,
}

POTION_DAMAGE_IDS = {
    "minecraft:water": 0,
    "minecraft:mundane": 1,
    "minecraft:thick": 3,
    "minecraft:awkward": 4,
    "minecraft:night_vision": 5,
    "minecraft:long_night_vision": 6,
    "minecraft:invisibility": 7,
    "minecraft:long_invisibility": 8,
    "minecraft:leaping": 9,
    "minecraft:long_leaping": 10,
    "minecraft:strong_leaping": 11,
    "minecraft:fire_resistance": 12,
    "minecraft:long_fire_resistance": 13,
    "minecraft:swiftness": 14,
    "minecraft:long_swiftness": 15,
    "minecraft:strong_swiftness": 16,
    "minecraft:slowness": 17,
    "minecraft:long_slowness": 18,
    "minecraft:water_breathing": 19,
    "minecraft:long_water_breathing": 20,
    "minecraft:healing": 21,
    "minecraft:strong_healing": 22,
    "minecraft:harming": 23,
    "minecraft:strong_harming": 24,
    "minecraft:poison": 25,
    "minecraft:long_poison": 26,
    "minecraft:strong_poison": 27,
    "minecraft:regeneration": 28,
    "minecraft:long_regeneration": 29,
    "minecraft:strong_regeneration": 30,
    "minecraft:strength": 31,
    "minecraft:long_strength": 32,
    "minecraft:strong_strength": 33,
    "minecraft:weakness": 34,
    "minecraft:long_weakness": 35,
    "minecraft:turtle_master": 37,
    "minecraft:long_turtle_master": 38,
    "minecraft:strong_turtle_master": 39,
    "minecraft:slow_falling": 40,
    "minecraft:long_slow_falling": 41,
    "minecraft:strong_slowness": 42,
    "minecraft:wind_charged": 43,
    "minecraft:weaving": 44,
    "minecraft:oozing": 45,
    "minecraft:infested": 46,
    "minecraft:freezing": 47,
    "minecraft:long_freezing": 48,
}

INSTRUMENT_IDS = {
    "minecraft:ponder_goat_horn": 0,
    "minecraft:sing_goat_horn": 1,
    "minecraft:seek_goat_horn": 2,
    "minecraft:feel_goat_horn": 3,
    "minecraft:admire_goat_horn": 4,
    "minecraft:call_goat_horn": 5,
    "minecraft:yearn_goat_horn": 6,
    "minecraft:dream_goat_horn": 7,
}

STEW_EFFECT_IDS = {
    "minecraft:night_vision": 0,
    "minecraft:jump_boost": 1,
    "minecraft:weakness": 2,
    "minecraft:blindness": 3,
    "minecraft:poison": 4,
    "minecraft:saturation": 5,
    "minecraft:fire_resistance": 7,
    "minecraft:regeneration": 8,
    "minecraft:wither": 9,
}

BANNER_PATTERNS = {
    "minecraft:base": "b",
    "minecraft:square_bottom_left": "bl",
    "minecraft:square_bottom_right": "br",
    "minecraft:square_top_left": "tl",
    "minecraft:square_top_right": "tr",
    "minecraft:stripe_bottom": "bs",
    "minecraft:stripe_top": "ts",
    "minecraft:stripe_left": "ls",
    "minecraft:stripe_right": "rs",
    "minecraft:stripe_center": "cs",
    "minecraft:stripe_middle": "ms",
    "minecraft:stripe_downright": "drs",
    "minecraft:stripe_downleft": "dls",
    "minecraft:small_stripes": "ss",
    "minecraft:cross": "cr",
    "minecraft:straight_cross": "sc",
    "minecraft:triangle_bottom": "bt",
    "minecraft:triangle_top": "tt",
    "minecraft:triangles_bottom": "bts",
    "minecraft:triangles_top": "tts",
    "minecraft:diagonal_left": "ld",
    "minecraft:diagonal_up_right": "rd",
    "minecraft:diagonal_up_left": "lud",
    "minecraft:diagonal_right": "rud",
    "minecraft:circle": "mc",
    "minecraft:rhombus": "mr",
    "minecraft:half_vertical": "vh",
    "minecraft:half_horizontal": "hh",
    "minecraft:half_vertical_right": "vhr",
    "minecraft:half_horizontal_bottom": "hhb",
    "minecraft:border": "bo",
    "minecraft:curly_border": "cbo",
    "minecraft:gradient": "gra",
    "minecraft:gradient_up": "gru",
    "minecraft:bricks": "bri",
    "minecraft:globe": "glb",
    "minecraft:creeper": "cre",
    "minecraft:skull": "sku",
    "minecraft:flower": "flo",
    "minecraft:mojang": "moj",
    "minecraft:piglin": "pig",
    "minecraft:flow": "flw",
    "minecraft:guster": "gus",
}

TRIM_MATERIALS = [
    "amethyst",
    "copper",
    "diamond",
    "emerald",
    "gold",
    "iron",
    "lapis",
    "netherite",
    "quartz",
    "redstone",
    "resin",
]

TRIM_PATTERNS = [
    "bolt",
    "coast",
    "dune",
    "eye",
    "flow",
    "host",
    "raiser",
    "rib",
    "sentry",
    "shaper",
    "silence",
    "snout",
    "spire",
    "tide",
    "vex",
    "ward",
    "wayfinder",
    "wild",
]

EXPLORER_MAP_DAMAGE = {
    "minecraft:ocean_monument_map": 3,
    "minecraft:woodland_mansion_map": 4,
    "minecraft:buried_treasure_map": 5,
    "minecraft:snowy_village_map": 7,
    "minecraft:taiga_village_map": 8,
    "minecraft:plains_village_map": 9,
    "minecraft:savanna_village_map": 10,
    "minecraft:desert_village_map": 11,
    "minecraft:jungle_pyramid_map": 12,
    "minecraft:swamp_hut_map": 13,
    "minecraft:buried_trial_chambers_map": 14,
    "minecraft:abandoned_camp_map": 15,
    "minecraft:buried_ancient_city_map": 23,
    "minecraft:buried_mineshaft_map": 24,
    "minecraft:desert_pyramid_map": 25,
    "minecraft:warm_ocean_ruins_map": 26,
}

# Pre-1.20.5 Java item IDs renamed in later Java releases -> current Bedrock item target.
LEGACY_ITEM_OVERRIDES = {
    "minecraft:cactus_green": "minecraft:green_dye",
    "minecraft:chain": "minecraft:iron_chain",
    "minecraft:dandelion_yellow": "minecraft:yellow_dye",
    "minecraft:grass": "minecraft:short_grass",
    "minecraft:grass_path": "minecraft:grass_path",
    "minecraft:pottery_shard_archer": "minecraft:archer_pottery_sherd",
    "minecraft:pottery_shard_arms_up": "minecraft:arms_up_pottery_sherd",
    "minecraft:pottery_shard_prize": "minecraft:prize_pottery_sherd",
    "minecraft:pottery_shard_skull": "minecraft:skull_pottery_sherd",
    "minecraft:rose_red": "minecraft:red_dye",
    "minecraft:scute": "minecraft:turtle_scute",
    "minecraft:sign": "minecraft:oak_sign",
    "minecraft:zombie_pigman_spawn_egg": "minecraft:zombie_pigman_spawn_egg",
}


def fetch_json(url: str) -> dict:
    req = urllib.request.Request(url, headers={"User-Agent": "nbt-to-mcstructure"})
    with urllib.request.urlopen(req) as resp:
        return json.loads(resp.read().decode("utf-8"))


def load_or_fetch_json(cache_path: Path | None, url: str) -> dict:
    if cache_path is not None and cache_path.exists():
        return json.loads(cache_path.read_text(encoding="utf-8"))
    data = fetch_json(url)
    if cache_path is not None:
        cache_path.parent.mkdir(parents=True, exist_ok=True)
        cache_path.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8", newline="\n")
    return data


def is_bedrock_block_item(item_meta: dict | None, block_meta: dict | None) -> bool:
    """Return True when the Bedrock item uses the block ID space (requires a Block tag)."""
    if not item_meta or not block_meta:
        return False
    ir = item_meta["raw_id"]
    br = block_meta["raw_id"]
    return ir == br or (ir < 0 and 255 - ir == br)


def format_default_block(block_id: str, block_meta: dict, default_props: dict[str, object]) -> str:
    parts = []
    for prop in block_meta.get("properties", []):
        name = prop["name"]
        val = default_props[name]
        sval = ("true" if val else "false") if isinstance(val, bool) else str(val)
        parts.append(f"{name}={sval}")
    return f"{block_id}[{','.join(sorted(parts))}]"


def build_items_mapping(
    java_items: list[str],
    blocksj2b: dict[str, str],
    bedsj2b: dict[str, int],
    mojang_items: dict[str, dict],
    mojang_blocks: dict[str, dict],
    default_props: dict[str, object],
) -> dict[str, dict]:
    blocks_by_java: dict[str, set[str]] = {}
    for jk, bv in blocksj2b.items():
        blocks_by_java.setdefault(jk.split("[")[0], set()).add(bv.split("[")[0])

    def make_entry(bedrock_id: str, damage: int = 0, fallback: bool = False) -> dict:
        entry: dict = {"name": bedrock_id}
        if damage:
            entry["damage"] = damage
        if is_bedrock_block_item(mojang_items.get(bedrock_id), mojang_blocks.get(bedrock_id)):
            entry["block"] = format_default_block(bedrock_id, mojang_blocks[bedrock_id], default_props)
        if fallback:
            entry["fallback"] = True
        return entry

    # Exact-name false friends and non-block renames where Java ID != Bedrock ID.
    overrides: dict[str, dict] = {
        "minecraft:air": {"name": "minecraft:air"},
        "minecraft:glow_item_frame": make_entry("minecraft:glow_frame"),
        "minecraft:item_frame": make_entry("minecraft:frame"),
        "minecraft:map": make_entry("minecraft:empty_map"),
        "minecraft:nether_brick": make_entry("minecraft:netherbrick"),
        "minecraft:tipped_arrow": make_entry("minecraft:arrow"),
        "minecraft:written_book": {"name": "minecraft:written_book"},
        "minecraft:zombified_piglin_spawn_egg": make_entry("minecraft:zombie_pigman_spawn_egg"),
        "minecraft:snow": make_entry("minecraft:snow_layer"),
        "minecraft:stone_stairs": make_entry("minecraft:normal_stone_stairs"),
        "minecraft:light": make_entry("minecraft:light_block_15"),
        "minecraft:debug_stick": make_entry("minecraft:stick", fallback=True),
        "minecraft:furnace_minecart": make_entry("minecraft:minecart", fallback=True),
        "minecraft:knowledge_book": make_entry("minecraft:book", fallback=True),
        "minecraft:spectral_arrow": make_entry("minecraft:arrow", fallback=True),
        "minecraft:test_block": {"name": "minecraft:unknown", "fallback": True},
        "minecraft:test_instance_block": {"name": "minecraft:unknown", "fallback": True},
    }
    for map_id, dmg in EXPLORER_MAP_DAMAGE.items():
        overrides[map_id] = make_entry("minecraft:filled_map", damage=dmg)
    for legacy_id, bedrock_id in LEGACY_ITEM_OVERRIDES.items():
        overrides[legacy_id] = make_entry(bedrock_id)

    mapping: dict[str, dict] = {}
    all_java_ids = sorted(set(java_items) | set(LEGACY_ITEM_OVERRIDES.keys()))

    for j_id in all_java_ids:
        if j_id in overrides:
            mapping[j_id] = overrides[j_id]
        elif j_id in bedsj2b:
            mapping[j_id] = make_entry("minecraft:bed", damage=bedsj2b[j_id])
        elif j_id.endswith("_banner") and j_id.replace("_banner", "_bed") in bedsj2b:
            dmg = 15 - bedsj2b[j_id.replace("_banner", "_bed")]
            mapping[j_id] = make_entry("minecraft:banner", damage=dmg)
        elif j_id in mojang_items:
            mapping[j_id] = make_entry(j_id)
        elif j_id in blocks_by_java:
            candidates = sorted(blocks_by_java[j_id])
            valid = [c for c in candidates if c in mojang_items and not c.endswith("_double_slab")]
            if not valid:
                valid = [c for c in candidates if c in mojang_items]
            if not valid:
                raise ValueError(f"No valid Bedrock item for Java block item {j_id} (candidates={candidates})")
            mapping[j_id] = make_entry(valid[0])
        else:
            raise ValueError(f"Unmapped Java item: {j_id}")

    return mapping


def validate_outputs(
    repo_root: Path,
    items_map: dict[str, dict],
    mojang_enchantments: set[str],
    mojang_potions: set[str],
    java_registries_path: Path | None,
    bds_registries_dir: Path | None,
) -> None:
    sys.path.insert(0, str(repo_root / "cli"))
    from java_structures import getBlockObject

    # Verify every "block" string parses through getBlockObject without warnings or errors.
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        for j_id, entry in items_map.items():
            if "block" in entry:
                getBlockObject(entry["block"], "bedrock")
    if caught:
        raise ValueError(f"getBlockObject emitted {len(caught)} warnings; first: {caught[0].message}")

    # Cross-check enchantment and potion tables against mojanga-samples metadata.
    bedrock_ench_aliases = {
        "minecraft:binding_curse": "minecraft:binding",
        "minecraft:infinity": "minecraft:bow_infinity",
        "minecraft:vanishing_curse": "minecraft:vanishing",
    }
    for j_ench in ENCHANTMENT_IDS:
        b_ench = bedrock_ench_aliases.get(j_ench, j_ench)
        if b_ench not in mojang_enchantments:
            raise ValueError(f"Enchantment {b_ench} missing from mojang-enchantments.json")

    for j_pot in POTION_DAMAGE_IDS:
        b_pot = j_pot.replace("night_vision", "nightvision")
        if b_pot not in mojang_potions:
            raise ValueError(f"Potion {b_pot} missing from mojang-potion-effects.json")

    if java_registries_path is not None:
        j_reg = json.loads(java_registries_path.read_text(encoding="utf-8"))
        j_items = set(j_reg["minecraft:item"]["entries"].keys())
        missing_j = sorted(j_items - set(items_map.keys()))
        if missing_j:
            raise ValueError(f"Missing {len(missing_j)} Java registry items: {missing_j[:10]}")
        j_potions = set(j_reg["minecraft:potion"]["entries"].keys()) - {"minecraft:luck"}
        missing_p = sorted(j_potions - set(POTION_DAMAGE_IDS.keys()))
        if missing_p:
            raise ValueError(f"Missing Java potions: {missing_p}")
        data_mc = java_registries_path.parent.parent / "data" / "minecraft"
        if data_mc.exists():
            expected_ench = {f"minecraft:{p.stem}" for p in (data_mc / "enchantment").glob("*.json")} - {"minecraft:sweeping_edge"}
            if expected_ench - set(ENCHANTMENT_IDS.keys()):
                raise ValueError(f"Missing Java enchantments: {sorted(expected_ench - set(ENCHANTMENT_IDS.keys()))}")
            expected_patterns = {f"minecraft:{p.stem}" for p in (data_mc / "banner_pattern").glob("*.json")}
            if expected_patterns - set(BANNER_PATTERNS.keys()):
                raise ValueError(f"Missing Java banner patterns: {sorted(expected_patterns - set(BANNER_PATTERNS.keys()))}")
            expected_inst = {f"minecraft:{p.stem}" for p in (data_mc / "instrument").glob("*.json")}
            if expected_inst - set(INSTRUMENT_IDS.keys()):
                raise ValueError(f"Missing Java instruments: {sorted(expected_inst - set(INSTRUMENT_IDS.keys()))}")
            expected_mat = {p.stem for p in (data_mc / "trim_material").glob("*.json")}
            if expected_mat - set(TRIM_MATERIALS):
                raise ValueError(f"Missing Java trim materials: {sorted(expected_mat - set(TRIM_MATERIALS))}")
            expected_trim = {p.stem for p in (data_mc / "trim_pattern").glob("*.json")}
            if expected_trim - set(TRIM_PATTERNS):
                raise ValueError(f"Missing Java trim patterns: {sorted(expected_trim - set(TRIM_PATTERNS))}")
        print(f"Validated against Java registries: {len(j_items)}/{len(j_items)} items, {len(j_potions)}/48 potions (+luck Java-only)")

    if bds_registries_dir is not None:
        bds_items = {
            e["id"]
            for e in json.loads((bds_registries_dir / "item_types.json").read_text(encoding="utf-8"))["items"]
        }
        bds_blocks = {
            e["id"]
            for e in json.loads((bds_registries_dir / "block_types.json").read_text(encoding="utf-8"))["blocks"]
        }
        bds_ench = json.loads((bds_registries_dir / "enchantment_id_map.json").read_text(encoding="utf-8"))
        bds_pot = json.loads((bds_registries_dir / "potion_damage_map.json").read_text(encoding="utf-8"))

        # written_book is omitted by BDS ItemTypes.getAll() but verified valid in BDS chest NBT.
        extra_valid_items = {"minecraft:written_book"}
        bad_targets = []
        for j_id, entry in items_map.items():
            b_name = entry["name"]
            if b_name not in bds_items and b_name not in bds_blocks and b_name not in extra_valid_items:
                bad_targets.append((j_id, b_name))
            if "block" in entry:
                blk_base = entry["block"].split("[")[0]
                if blk_base not in bds_blocks:
                    bad_targets.append((j_id, blk_base))
        if bad_targets:
            raise ValueError(f"Invalid BDS targets ({len(bad_targets)}): {bad_targets[:10]}")

        bds_ench_aliases = {
            "minecraft:binding_curse": "binding",
            "minecraft:vanishing_curse": "vanishing",
        }
        for j_ench, num_id in ENCHANTMENT_IDS.items():
            b_key = bds_ench_aliases.get(j_ench, j_ench.removeprefix("minecraft:"))
            if bds_ench[b_key]["bedrock_numeric_id"] != num_id:
                raise ValueError(f"Enchantment ID mismatch for {j_ench}: {num_id} != {bds_ench[b_key]['bedrock_numeric_id']}")

        for j_pot, dmg in POTION_DAMAGE_IDS.items():
            b_key = j_pot.replace("night_vision", "nightvision")
            if bds_pot["Consume"][b_key]["damage"] != dmg:
                raise ValueError(f"Potion damage mismatch for {j_pot}: {dmg} != {bds_pot['Consume'][b_key]['damage']}")

        print(
            f"Validated against live BDS registries: {len(items_map)}/{len(items_map)} item entries "
            f"(0 invalid), {len(ENCHANTMENT_IDS)}/{len(bds_ench)} enchantments, "
            f"{len(POTION_DAMAGE_IDS)}/{len(bds_pot['Consume'])} potions"
        )


def write_json(path: Path, data: dict) -> None:
    path.write_text(json.dumps(data, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")


def main() -> None:
    repo_root = Path(__file__).resolve().parent.parent
    data_dir = repo_root / "cli" / "data"
    versions_path = data_dir / "versions.json"

    parser = argparse.ArgumentParser()
    parser.add_argument("--cache-dir", type=Path, default=None)
    parser.add_argument("--java-registries", type=Path, default=None)
    parser.add_argument("--bds-registries", type=Path, default=None)
    args = parser.parse_args()

    versions = json.loads(versions_path.read_text(encoding="utf-8"))
    bedrock_tag = versions["bedrock_tag"]
    java_version = versions["java"]

    def bs_url(filename: str) -> str:
        return BEDROCK_SAMPLES_URL.format(tag=bedrock_tag, filename=filename)

    def cache_file(name: str) -> Path | None:
        return args.cache_dir / name if args.cache_dir is not None else None

    mojang_items_raw = load_or_fetch_json(cache_file("mojang-items.json"), bs_url("mojang-items.json"))
    mojang_blocks_raw = load_or_fetch_json(cache_file("mojang-blocks.json"), bs_url("mojang-blocks.json"))
    mojang_ench_raw = load_or_fetch_json(cache_file("mojang-enchantments.json"), bs_url("mojang-enchantments.json"))
    mojang_pot_raw = load_or_fetch_json(cache_file("mojang-potion-effects.json"), bs_url("mojang-potion-effects.json"))
    java_items_raw = load_or_fetch_json(
        cache_file(f"java-{java_version}-items.json"),
        CHUNKER_JAVA_ITEMS_URL.format(version=java_version),
    )

    blocksj2b = json.loads((data_dir / "blocksJ2B.json").read_text(encoding="utf-8"))
    bedsj2b = json.loads((data_dir / "bedsJ2B.json").read_text(encoding="utf-8"))

    mojang_items = {e["name"]: e for e in mojang_items_raw["data_items"]}
    mojang_blocks = {e["name"]: e for e in mojang_blocks_raw["data_items"]}
    default_props = {p["name"]: p["values"][0]["value"] for p in mojang_blocks_raw["block_properties"]}

    items_map = build_items_mapping(
        sorted(java_items_raw.keys()),
        blocksj2b,
        bedsj2b,
        mojang_items,
        mojang_blocks,
        default_props,
    )

    validate_outputs(
        repo_root,
        items_map,
        {e["name"] for e in mojang_ench_raw["data_items"]},
        {e["name"] for e in mojang_pot_raw["data_items"]},
        args.java_registries,
        args.bds_registries,
    )

    write_json(data_dir / "itemsJ2B.json", items_map)
    write_json(data_dir / "enchantmentsJ2B.json", ENCHANTMENT_IDS)
    write_json(data_dir / "potionsJ2B.json", POTION_DAMAGE_IDS)
    write_json(data_dir / "instrumentsJ2B.json", INSTRUMENT_IDS)
    write_json(data_dir / "stew_effectsJ2B.json", STEW_EFFECT_IDS)
    write_json(data_dir / "banner_patternsJ2B.json", BANNER_PATTERNS)
    write_json(
        data_dir / "trimsJ2B.json",
        {
            "materials": {f"minecraft:{m}": m for m in TRIM_MATERIALS},
            "patterns": {f"minecraft:{p}": p for p in TRIM_PATTERNS},
        },
    )

    versions["itemsJ2B"] = versions["bedrock"]
    versions_path.write_text(json.dumps(versions, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(f"Wrote {len(items_map)} item mappings and 6 auxiliary JSONs to {data_dir}")


if __name__ == "__main__":
    main()
