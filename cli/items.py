"""Convert Java Edition item compounds to Bedrock Edition item compounds."""
import json
import os
import warnings
from pynbt import (
    TAG_Byte,
    TAG_Byte_Array,
    TAG_Compound,
    TAG_Int,
    TAG_List,
    TAG_Short,
    TAG_String,
)

script_dir = os.path.dirname(os.path.abspath(__file__))
with open(os.path.join(script_dir, "config.json"), "r", encoding="utf-8") as f:
    _config = json.load(f)
_data_dir = os.path.join(script_dir, _config["data_path"])

with open(os.path.join(_data_dir, "itemsJ2B.json"), "r", encoding="utf-8") as f:
    itemsj2b: dict[str, dict] = json.load(f)

with open(os.path.join(_data_dir, "enchantmentsJ2B.json"), "r", encoding="utf-8") as f:
    enchantmentsj2b: dict[str, int] = json.load(f)

with open(os.path.join(_data_dir, "potionsJ2B.json"), "r", encoding="utf-8") as f:
    potionsj2b: dict[str, int] = json.load(f)

with open(os.path.join(_data_dir, "instrumentsJ2B.json"), "r", encoding="utf-8") as f:
    instrumentsj2b: dict[str, int] = json.load(f)

with open(os.path.join(_data_dir, "stew_effectsJ2B.json"), "r", encoding="utf-8") as f:
    stew_effectsj2b: dict[str, int] = json.load(f)

with open(os.path.join(_data_dir, "banner_patternsJ2B.json"), "r", encoding="utf-8") as f:
    banner_patternsj2b: dict[str, str] = json.load(f)

with open(os.path.join(_data_dir, "trimsJ2B.json"), "r", encoding="utf-8") as f:
    trimsj2b: dict[str, dict[str, str]] = json.load(f)

TEXT_COLOR_CODES = {
    "black": "0",
    "dark_blue": "1",
    "dark_green": "2",
    "dark_aqua": "3",
    "dark_red": "4",
    "dark_purple": "5",
    "gold": "6",
    "gray": "7",
    "dark_gray": "8",
    "blue": "9",
    "green": "a",
    "aqua": "b",
    "red": "c",
    "light_purple": "d",
    "yellow": "e",
    "white": "f",
}

BEDROCK_DYE_COLORS = {
    "black": 0,
    "red": 1,
    "green": 2,
    "brown": 3,
    "blue": 4,
    "purple": 5,
    "cyan": 6,
    "light_gray": 7,
    "gray": 8,
    "pink": 9,
    "lime": 10,
    "yellow": 11,
    "light_blue": 12,
    "magenta": 13,
    "orange": 14,
    "white": 15,
}

FIREWORK_DYE_RGB = (
    (0, 0x1E, 0x1B, 0x1B),
    (1, 0xB3, 0x31, 0x2C),
    (2, 0x3B, 0x51, 0x1A),
    (3, 0x51, 0x30, 0x1A),
    (4, 0x25, 0x31, 0x92),
    (5, 0x7B, 0x2F, 0xBE),
    (6, 0x28, 0x76, 0x97),
    (7, 0xAB, 0xAB, 0xAB),
    (8, 0x43, 0x43, 0x43),
    (9, 0xD8, 0x81, 0x98),
    (10, 0x41, 0xCD, 0x34),
    (11, 0xDE, 0xCF, 0x2A),
    (12, 0x66, 0x89, 0xD3),
    (13, 0xC3, 0x54, 0xCD),
    (14, 0xEB, 0x88, 0x44),
    (15, 0xF0, 0xF0, 0xF0),
)

EXACT_FIREWORK_RGB = {
    0xFF0000: 1,
    0x00FF00: 10,
    0x0000FF: 4,
    0xFFFF00: 11,
    0xFFFFFF: 15,
    0x000000: 0,
}

FIREWORK_SHAPES = {
    "small_ball": 0,
    "large_ball": 1,
    "star": 2,
    "creeper": 3,
    "burst": 4,
}

LEGACY_EFFECT_IDS = {
    8: "minecraft:jump_boost",
    10: "minecraft:regeneration",
    12: "minecraft:fire_resistance",
    15: "minecraft:blindness",
    16: "minecraft:night_vision",
    18: "minecraft:weakness",
    19: "minecraft:poison",
    20: "minecraft:wither",
    23: "minecraft:saturation",
}


def format_text_component(component) -> str:
    """Convert a Java text component (str, list, or dict/TAG_Compound) to Bedrock section-sign text.
    @param component Java text component value.
    """
    if isinstance(component, str):
        return component
    if isinstance(component, TAG_String):
        return component.value
    if isinstance(component, (list, TAG_List)):
        return "".join(format_text_component(item) for item in component)
    if not isinstance(component, (dict, TAG_Compound)):
        return str(component)

    def _val(key, default=None):
        entry = component.get(key, default)
        return entry.value if hasattr(entry, "value") else entry

    codes = []
    color = _val("color")
    if isinstance(color, str) and color in TEXT_COLOR_CODES:
        codes.append("§" + TEXT_COLOR_CODES[color])
    if _val("obfuscated"):
        codes.append("§k")
    if _val("bold"):
        codes.append("§l")
    if _val("italic"):
        codes.append("§o")

    text = _val("text")
    if text is None:
        text = _val("", "")
    result = "".join(codes) + str(text)
    extra = component.get("extra")
    if extra is not None:
        result += format_text_component(extra)
    return result


def parse_text_tag(tag) -> str:
    """Parse a Java text tag (NBT compound/list or JSON/plain string) into Bedrock text.
    @param tag Java text TAG_* value.
    """
    if isinstance(tag, (TAG_Compound, TAG_List)):
        return format_text_component(tag)
    raw = tag.value if hasattr(tag, "value") else str(tag)
    try:
        parsed = json.loads(raw)
    except json.JSONDecodeError:
        return raw
    if isinstance(parsed, (dict, list)):
        return format_text_component(parsed)
    return parsed if isinstance(parsed, str) else raw


def _rgb_to_firework_dye(rgb: int) -> int:
    rgb = rgb & 0xFFFFFF
    if rgb in EXACT_FIREWORK_RGB:
        return EXACT_FIREWORK_RGB[rgb]
    r = (rgb >> 16) & 0xFF
    g = (rgb >> 8) & 0xFF
    b = rgb & 0xFF
    best_code = 15
    best_dist = 1 << 30
    for code, dr, dg, db in FIREWORK_DYE_RGB:
        dist = (r - dr) ** 2 + (g - dg) ** 2 + (b - db) ** 2
        if dist < best_dist:
            best_dist = dist
            best_code = code
    return best_code


def _extract_potion_id(java_item) -> str | None:
    components = java_item.get("components")
    if components is not None and "minecraft:potion_contents" in components:
        potion_tag = components["minecraft:potion_contents"].get("potion")
        if potion_tag is not None:
            return potion_tag.value
    tag = java_item.get("tag")
    if tag is not None and "Potion" in tag:
        return tag["Potion"].value
    return None


def _extract_instrument_id(java_item) -> str:
    components = java_item.get("components")
    if components is not None and "minecraft:instrument" in components:
        inst = components["minecraft:instrument"]
        if hasattr(inst, "value") and isinstance(inst.value, str):
            return inst.value
    tag = java_item.get("tag")
    if tag is not None and "instrument" in tag:
        return tag["instrument"].value
    return "minecraft:ponder_goat_horn"


def _extract_stew_effect_id(java_item) -> str | None:
    components = java_item.get("components")
    if components is not None and "minecraft:suspicious_stew_effects" in components:
        effects = components["minecraft:suspicious_stew_effects"]
        if len(effects) > 0 and "id" in effects[0]:
            return effects[0]["id"].value
    tag = java_item.get("tag")
    if tag is not None and "Effects" in tag and len(tag["Effects"]) > 0:
        first = tag["Effects"][0]
        if "id" in first:
            return first["id"].value
        if "EffectId" in first:
            return LEGACY_EFFECT_IDS.get(first["EffectId"].value)
    return None


def _get_aux_damage(java_id: str, java_item, base_damage: int) -> int:
    if java_id in ("minecraft:potion", "minecraft:splash_potion", "minecraft:lingering_potion"):
        potion_id = _extract_potion_id(java_item)
        return potionsj2b.get(potion_id, base_damage) if potion_id else base_damage
    if java_id == "minecraft:tipped_arrow":
        potion_id = _extract_potion_id(java_item)
        if potion_id and potion_id in potionsj2b:
            return potionsj2b[potion_id] + 1
        return base_damage
    if java_id == "minecraft:goat_horn":
        return instrumentsj2b.get(_extract_instrument_id(java_item), base_damage)
    if java_id == "minecraft:suspicious_stew":
        effect_id = _extract_stew_effect_id(java_item)
        return stew_effectsj2b.get(effect_id, base_damage) if effect_id else base_damage
    return base_damage


def _extract_block_predicate_list(comp_or_list) -> list[str]:
    names: list[str] = []
    if isinstance(comp_or_list, (list, TAG_List)):
        for entry in comp_or_list:
            if hasattr(entry, "value") and isinstance(entry.value, str):
                names.append(entry.value)
            elif isinstance(entry, (dict, TAG_Compound)) and "blocks" in entry:
                names.extend(_extract_block_predicate_list(entry["blocks"]))
    elif isinstance(comp_or_list, (dict, TAG_Compound)):
        if "blocks" in comp_or_list:
            blocks = comp_or_list["blocks"]
            if hasattr(blocks, "value") and isinstance(blocks.value, str):
                names.append(blocks.value)
            else:
                names.extend(_extract_block_predicate_list(blocks))
        if "predicates" in comp_or_list:
            names.extend(_extract_block_predicate_list(comp_or_list["predicates"]))
    elif hasattr(comp_or_list, "value") and isinstance(comp_or_list.value, str):
        names.append(comp_or_list.value)

    mapped: list[str] = []
    for block_id in names:
        clean = block_id.lstrip("#")
        entry = itemsj2b.get(clean)
        if entry is not None and "block" in entry:
            mapped.append(entry["block"].split("[")[0])
        elif not block_id.startswith("#"):
            mapped.append(block_id)
    return mapped


def _extract_enchantments(components, tag) -> list[dict]:
    ench_list: list[dict] = []
    if components is not None:
        for comp_key in ("minecraft:enchantments", "minecraft:stored_enchantments"):
            comp = components.get(comp_key)
            if comp is None:
                continue
            levels = comp.get("levels", comp) if isinstance(comp, (dict, TAG_Compound)) else {}
            for ench_id, lvl_tag in levels.items():
                if ench_id in enchantmentsj2b:
                    ench_list.append({
                        "id": TAG_Short(enchantmentsj2b[ench_id]),
                        "lvl": TAG_Short(lvl_tag.value),
                    })
    if tag is not None:
        for tag_key in ("Enchantments", "StoredEnchantments"):
            entries = tag.get(tag_key)
            if entries is None:
                continue
            for entry in entries:
                ench_id = entry["id"].value
                if ench_id in enchantmentsj2b:
                    ench_list.append({
                        "id": TAG_Short(enchantmentsj2b[ench_id]),
                        "lvl": TAG_Short(entry["lvl"].value),
                    })
    return ench_list


def _convert_firework_explosion(explosion, modern: bool) -> dict:
    if modern:
        colors_raw = [c.value for c in explosion.get("colors", [])]
        fades_raw = [c.value for c in explosion.get("fade_colors", [])]
        shape = explosion["shape"].value if "shape" in explosion else "small_ball"
        ftype = FIREWORK_SHAPES.get(shape, 0)
        flicker = 1 if ("has_twinkle" in explosion and explosion["has_twinkle"].value) else 0
        trail = 1 if ("has_trail" in explosion and explosion["has_trail"].value) else 0
    else:
        colors_raw = list(explosion["Colors"].value) if "Colors" in explosion else []
        fades_raw = list(explosion["FadeColors"].value) if "FadeColors" in explosion else []
        ftype = explosion["Type"].value if "Type" in explosion else 0
        flicker = 1 if ("Flicker" in explosion and explosion["Flicker"].value) else 0
        trail = 1 if ("Trail" in explosion and explosion["Trail"].value) else 0

    return {
        "FireworkColor": TAG_Byte_Array(bytes(_rgb_to_firework_dye(c) for c in colors_raw)),
        "FireworkFade": TAG_Byte_Array(bytes(_rgb_to_firework_dye(c) for c in fades_raw)),
        "FireworkFlicker": TAG_Byte(flicker),
        "FireworkTrail": TAG_Byte(trail),
        "FireworkType": TAG_Byte(ftype),
    }


def _convert_banner_patterns(patterns_tag, modern: bool) -> list[dict]:
    out: list[dict] = []
    for entry in patterns_tag:
        if modern:
            color = BEDROCK_DYE_COLORS.get(entry["color"].value, 15)
            pat_id = entry["pattern"].value
            pat = banner_patternsj2b.get(pat_id, pat_id.removeprefix("minecraft:"))
        else:
            color = 15 - entry["Color"].value
            pat_id = entry["Pattern"].value
            pat = banner_patternsj2b.get(pat_id, pat_id)
        out.append({
            "Color": TAG_Int(color),
            "Pattern": TAG_String(pat),
        })
    return out


def _convert_book_pages(pages_tag, parse_json: bool) -> list[dict]:
    pages: list[dict] = []
    for entry in pages_tag:
        raw_tag = entry["raw"] if isinstance(entry, (dict, TAG_Compound)) and "raw" in entry else entry
        text = parse_text_tag(raw_tag) if parse_json else (raw_tag.value if hasattr(raw_tag, "value") else str(raw_tag))
        pages.append({
            "photoname": TAG_String(""),
            "text": TAG_String(text),
        })
    return pages


def _build_item_tag(
    java_id: str,
    bedrock_name: str,
    java_item,
    block_builder,
    unmapped_items: dict[str, None] | None,
) -> dict:
    components = java_item.get("components")
    legacy_tag = java_item.get("tag")
    be_tag: dict = {}

    # Durability damage, unbreakable, and repair cost
    if components is not None:
        if "minecraft:damage" in components:
            be_tag["Damage"] = TAG_Int(components["minecraft:damage"].value)
        if "minecraft:unbreakable" in components:
            be_tag["Unbreakable"] = TAG_Byte(1)
        if "minecraft:repair_cost" in components:
            be_tag["RepairCost"] = TAG_Int(components["minecraft:repair_cost"].value)
    elif legacy_tag is not None:
        if "Damage" in legacy_tag:
            be_tag["Damage"] = TAG_Int(legacy_tag["Damage"].value)
        if "Unbreakable" in legacy_tag and legacy_tag["Unbreakable"].value:
            be_tag["Unbreakable"] = TAG_Byte(1)
        if "RepairCost" in legacy_tag:
            be_tag["RepairCost"] = TAG_Int(legacy_tag["RepairCost"].value)

    # Display name and lore
    display: dict = {}
    if components is not None:
        if "minecraft:custom_name" in components:
            display["Name"] = TAG_String(parse_text_tag(components["minecraft:custom_name"]))
        if "minecraft:lore" in components:
            display["Lore"] = TAG_List(
                TAG_String,
                [TAG_String(parse_text_tag(line)) for line in components["minecraft:lore"]],
            )
    elif legacy_tag is not None and "display" in legacy_tag:
        leg_disp = legacy_tag["display"]
        if "Name" in leg_disp:
            display["Name"] = TAG_String(parse_text_tag(leg_disp["Name"]))
        if "Lore" in leg_disp:
            display["Lore"] = TAG_List(
                TAG_String,
                [TAG_String(parse_text_tag(line)) for line in leg_disp["Lore"]],
            )
        if "color" in leg_disp:
            rgb = leg_disp["color"].value & 0xFFFFFF
            be_tag["customColor"] = TAG_Int(rgb - 0x1000000)
    if display:
        be_tag["display"] = TAG_Compound(display)

    # Dyed color (1.20.5+ component)
    if components is not None and "minecraft:dyed_color" in components:
        dyed = components["minecraft:dyed_color"]
        rgb_tag = dyed["rgb"] if isinstance(dyed, (dict, TAG_Compound)) and "rgb" in dyed else dyed
        be_tag["customColor"] = TAG_Int((rgb_tag.value & 0xFFFFFF) - 0x1000000)

    # Enchantments
    ench_list = _extract_enchantments(components, legacy_tag)
    if ench_list:
        be_tag["ench"] = TAG_List(TAG_Compound, ench_list)

    # Armor trim
    trim_comp = None
    if components is not None and "minecraft:trim" in components:
        trim_comp = components["minecraft:trim"]
    elif legacy_tag is not None and "Trim" in legacy_tag:
        trim_comp = legacy_tag["Trim"]
    if trim_comp is not None and "material" in trim_comp and "pattern" in trim_comp:
        mat = trimsj2b["materials"].get(trim_comp["material"].value)
        pat = trimsj2b["patterns"].get(trim_comp["pattern"].value)
        if mat and pat:
            be_tag["Trim"] = TAG_Compound({
                "Material": TAG_String(mat),
                "Pattern": TAG_String(pat),
            })

    # Books
    if bedrock_name == "minecraft:written_book":
        if components is not None and "minecraft:written_book_content" in components:
            wb = components["minecraft:written_book_content"]
            title_tag = wb["title"] if "title" in wb else None
            title = parse_text_tag(title_tag["raw"] if isinstance(title_tag, (dict, TAG_Compound)) and "raw" in title_tag else title_tag) if title_tag is not None else ""
            be_tag["author"] = TAG_String(wb["author"].value if "author" in wb else "")
            be_tag["title"] = TAG_String(title)
            be_tag["generation"] = TAG_Int(wb["generation"].value if "generation" in wb else 0)
            be_tag["xuid"] = TAG_String("")
            if "pages" in wb:
                be_tag["pages"] = TAG_List(TAG_Compound, _convert_book_pages(wb["pages"], True))
        elif legacy_tag is not None:
            be_tag["author"] = TAG_String(legacy_tag["author"].value if "author" in legacy_tag else "")
            be_tag["title"] = TAG_String(legacy_tag["title"].value if "title" in legacy_tag else "")
            be_tag["generation"] = TAG_Int(legacy_tag["generation"].value if "generation" in legacy_tag else 0)
            be_tag["xuid"] = TAG_String("")
            if "pages" in legacy_tag:
                be_tag["pages"] = TAG_List(TAG_Compound, _convert_book_pages(legacy_tag["pages"], True))
    elif bedrock_name == "minecraft:writable_book":
        if components is not None and "minecraft:writable_book_content" in components:
            wb = components["minecraft:writable_book_content"]
            if "pages" in wb:
                be_tag["pages"] = TAG_List(TAG_Compound, _convert_book_pages(wb["pages"], False))
        elif legacy_tag is not None and "pages" in legacy_tag:
            be_tag["pages"] = TAG_List(TAG_Compound, _convert_book_pages(legacy_tag["pages"], False))

    # Fireworks
    if bedrock_name == "minecraft:firework_rocket":
        if components is not None and "minecraft:fireworks" in components:
            fw = components["minecraft:fireworks"]
            explosions = [
                _convert_firework_explosion(ex, True)
                for ex in fw.get("explosions", [])
            ]
            be_tag["Fireworks"] = TAG_Compound({
                "Flight": TAG_Byte(fw["flight_duration"].value if "flight_duration" in fw else 1),
                "Explosions": TAG_List(TAG_Compound, explosions),
            })
        elif legacy_tag is not None and "Fireworks" in legacy_tag:
            fw = legacy_tag["Fireworks"]
            explosions = [
                _convert_firework_explosion(ex, False)
                for ex in fw.get("Explosions", [])
            ]
            be_tag["Fireworks"] = TAG_Compound({
                "Flight": TAG_Byte(fw["Flight"].value if "Flight" in fw else 1),
                "Explosions": TAG_List(TAG_Compound, explosions),
            })
    elif bedrock_name == "minecraft:firework_star":
        if components is not None and "minecraft:firework_explosion" in components:
            be_tag["FireworksItem"] = TAG_Compound(
                _convert_firework_explosion(components["minecraft:firework_explosion"], True)
            )
        elif legacy_tag is not None and "Explosion" in legacy_tag:
            be_tag["FireworksItem"] = TAG_Compound(
                _convert_firework_explosion(legacy_tag["Explosion"], False)
            )

    # Banners & Shields
    if bedrock_name == "minecraft:banner":
        is_ominous = (
            components is not None
            and "minecraft:item_name" in components
            and "ominous_banner" in parse_text_tag(components["minecraft:item_name"])
        )
        be_tag["Type"] = TAG_Int(1 if is_ominous else 0)
        if components is not None and "minecraft:banner_patterns" in components:
            be_tag["Patterns"] = TAG_List(
                TAG_Compound,
                _convert_banner_patterns(components["minecraft:banner_patterns"], True),
            )
        elif legacy_tag is not None and "BlockEntityTag" in legacy_tag and "Patterns" in legacy_tag["BlockEntityTag"]:
            be_tag["Patterns"] = TAG_List(
                TAG_Compound,
                _convert_banner_patterns(legacy_tag["BlockEntityTag"]["Patterns"], False),
            )
    elif bedrock_name == "minecraft:shield":
        if components is not None:
            if "minecraft:base_color" in components:
                be_tag["Base"] = TAG_Int(BEDROCK_DYE_COLORS.get(components["minecraft:base_color"].value, 15))
            if "minecraft:banner_patterns" in components:
                be_tag["Patterns"] = TAG_List(
                    TAG_Compound,
                    _convert_banner_patterns(components["minecraft:banner_patterns"], True),
                )
        elif legacy_tag is not None and "BlockEntityTag" in legacy_tag:
            bet = legacy_tag["BlockEntityTag"]
            if "Base" in bet:
                be_tag["Base"] = TAG_Int(15 - bet["Base"].value)
            if "Patterns" in bet:
                be_tag["Patterns"] = TAG_List(
                    TAG_Compound,
                    _convert_banner_patterns(bet["Patterns"], False),
                )

    # Shulker box nested Items
    if bedrock_name.endswith("shulker_box"):
        if components is not None and "minecraft:container" in components:
            nested = [
                convert_item(
                    entry["item"],
                    block_builder,
                    slot=entry["slot"].value,
                    unmapped_items=unmapped_items,
                )
                for entry in components["minecraft:container"]
            ]
            if nested:
                be_tag["Items"] = TAG_List(TAG_Compound, nested)
        elif legacy_tag is not None and "BlockEntityTag" in legacy_tag and "Items" in legacy_tag["BlockEntityTag"]:
            nested = [
                convert_item(entry, block_builder, unmapped_items=unmapped_items)
                for entry in legacy_tag["BlockEntityTag"]["Items"]
            ]
            if nested:
                be_tag["Items"] = TAG_List(TAG_Compound, nested)

    # Bundle nested Items
    if bedrock_name == "minecraft:bundle" or bedrock_name.endswith("_bundle"):
        if components is not None and "minecraft:bundle_contents" in components:
            nested = [
                convert_item(
                    entry,
                    block_builder,
                    slot=idx,
                    unmapped_items=unmapped_items,
                )
                for idx, entry in enumerate(components["minecraft:bundle_contents"])
            ]
            if nested:
                be_tag["storage_item_component_content"] = TAG_List(TAG_Compound, nested)
        elif legacy_tag is not None and "Items" in legacy_tag:
            nested = [
                convert_item(entry, block_builder, slot=idx, unmapped_items=unmapped_items)
                for idx, entry in enumerate(legacy_tag["Items"])
            ]
            if nested:
                be_tag["storage_item_component_content"] = TAG_List(TAG_Compound, nested)

    return be_tag


def convert_item(
    java_item,
    block_builder,
    slot: int | None = None,
    unmapped_items: dict[str, None] | None = None,
) -> dict:
    """Convert a single Java item compound into a Bedrock item tag dict.
    @param java_item Java item TAG_Compound or dict.
    @param block_builder Callable converting a Bedrock blockstate string into a Block dict.
    @param slot Optional override slot index when not stored on java_item.
    @param unmapped_items Optional dict collecting unmapped item IDs.
    @returns Bedrock item compound dict.
    """
    java_id = java_item["id"].value
    count_tag = java_item.get("count", java_item.get("Count"))
    count = count_tag.value if count_tag is not None else 1
    item_slot = slot if slot is not None else (java_item["Slot"].value if "Slot" in java_item else 0)

    mapping = itemsj2b.get(java_id)
    if mapping is not None:
        bedrock_name = mapping["name"]
        base_damage = mapping.get("damage", 0)
        block_state_str = mapping.get("block")
    else:
        bedrock_name = java_id
        base_damage = 0
        block_state_str = None
        ns, sep, name = java_id.partition(":")
        is_custom = bool(sep and ns and name and ns != "minecraft")
        if not is_custom and unmapped_items is not None:
            unmapped_items[java_id] = None

    damage = _get_aux_damage(java_id, java_item, base_damage)
    result: dict = {
        "Count": TAG_Byte(count),
        "Damage": TAG_Short(damage),
        "Name": TAG_String(bedrock_name),
        "Slot": TAG_Byte(item_slot),
        "WasPickedUp": TAG_Byte(0),
    }
    if block_state_str is not None:
        result["Block"] = TAG_Compound(block_builder(block_state_str))

    components = java_item.get("components")
    legacy_tag = java_item.get("tag")
    if components is not None:
        if "minecraft:can_place_on" in components:
            blocks = _extract_block_predicate_list(components["minecraft:can_place_on"])
            if blocks:
                result["CanPlaceOn"] = TAG_List(TAG_String, [TAG_String(b) for b in blocks])
        if "minecraft:can_break" in components:
            blocks = _extract_block_predicate_list(components["minecraft:can_break"])
            if blocks:
                result["CanDestroy"] = TAG_List(TAG_String, [TAG_String(b) for b in blocks])
    elif legacy_tag is not None:
        if "CanPlaceOn" in legacy_tag:
            blocks = _extract_block_predicate_list(legacy_tag["CanPlaceOn"])
            if blocks:
                result["CanPlaceOn"] = TAG_List(TAG_String, [TAG_String(b) for b in blocks])
        if "CanDestroy" in legacy_tag:
            blocks = _extract_block_predicate_list(legacy_tag["CanDestroy"])
            if blocks:
                result["CanDestroy"] = TAG_List(TAG_String, [TAG_String(b) for b in blocks])

    be_tag = _build_item_tag(java_id, bedrock_name, java_item, block_builder, unmapped_items)
    if be_tag:
        result["tag"] = TAG_Compound(be_tag)
    return result


def convert_items(
    items,
    block_builder,
    unmapped_items: dict[str, None] | None = None,
) -> list[dict]:
    """Convert a list of Java item compounds into Bedrock item dicts.
    @param items Sequence of Java item TAG_Compounds.
    @param block_builder Callable converting a Bedrock blockstate string into a Block dict.
    @param unmapped_items Optional dict collecting unmapped item IDs across a structure.
    @returns List of Bedrock item dicts.
    """
    local_unmapped: dict[str, None] | None = {} if unmapped_items is None else unmapped_items
    converted = [
        convert_item(item, block_builder, unmapped_items=local_unmapped)
        for item in items
    ]
    if unmapped_items is None and local_unmapped:
        warnings.warn(
            f"{len(local_unmapped)} unmapped item(s) kept as-is: {', '.join(local_unmapped)}"
        )
    return converted
