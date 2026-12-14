"""Convert Java Edition item compounds to Bedrock Edition item compounds."""
import json
import os
import warnings
from pynbt import TAG_Byte, TAG_Compound, TAG_Short, TAG_String

script_dir = os.path.dirname(os.path.abspath(__file__))
with open(os.path.join(script_dir, "config.json"), "r", encoding="utf-8") as f:
    _config = json.load(f)
_data_dir = os.path.join(script_dir, _config["data_path"])

with open(os.path.join(_data_dir, "itemsJ2B.json"), "r", encoding="utf-8") as f:
    itemsj2b: dict[str, dict] = json.load(f)

with open(os.path.join(_data_dir, "potionsJ2B.json"), "r", encoding="utf-8") as f:
    potionsj2b: dict[str, int] = json.load(f)

with open(os.path.join(_data_dir, "instrumentsJ2B.json"), "r", encoding="utf-8") as f:
    instrumentsj2b: dict[str, int] = json.load(f)

with open(os.path.join(_data_dir, "stew_effectsJ2B.json"), "r", encoding="utf-8") as f:
    stew_effectsj2b: dict[str, int] = json.load(f)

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
    result = {
        "Count": TAG_Byte(count),
        "Damage": TAG_Short(damage),
        "Name": TAG_String(bedrock_name),
        "Slot": TAG_Byte(item_slot),
        "WasPickedUp": TAG_Byte(0),
    }
    if block_state_str is not None:
        result["Block"] = TAG_Compound(block_builder(block_state_str))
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
