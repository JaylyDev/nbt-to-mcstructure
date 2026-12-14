"""Tests for Java-to-Bedrock item ID, Block tag, aux Damage, warnings, and custom items."""
import io
import warnings
import pytest
from java_structures import MC_VERSION, getStructureBlockIndex, getVersion, javaToBedrock
from pynbt import (
    NBTFile,
    TAG_Byte,
    TAG_Compound,
    TAG_Int,
    TAG_List,
    TAG_String,
)
from structure_v2 import decompress_structure


def convert_chest_items(
    items: list[TAG_Compound],
    format_version: int = 2,
    structure_version: str = MC_VERSION,
) -> list[TAG_Compound]:
    nbt = NBTFile(value={
        "size": TAG_List(TAG_Int, [TAG_Int(1), TAG_Int(1), TAG_Int(1)]),
        "palette": TAG_List(TAG_Compound, [
            TAG_Compound({
                "id": TAG_String("minecraft:chest"),
                "properties": TAG_Compound({
                    "facing": TAG_String("north"),
                    "type": TAG_String("single"),
                    "waterlogged": TAG_String("false"),
                }),
            })
        ]),
        "blocks": TAG_List(TAG_Compound, [
            TAG_Compound({
                "pos": TAG_List(TAG_Int, [TAG_Int(0), TAG_Int(0), TAG_Int(0)]),
                "state": TAG_Int(0),
                "nbt": TAG_Compound({
                    "id": TAG_String("minecraft:chest"),
                    "Items": TAG_List(TAG_Compound, items),
                }),
            })
        ]),
        "entities": TAG_List(TAG_Compound, []),
    })
    converted, _ = javaToBedrock(
        nbt, "item_test", {}, format_version=format_version, structure_version=structure_version
    )
    buf = io.BytesIO()
    converted.save(buf.write, True)
    buf.seek(0)
    loaded = NBTFile(buf, little_endian=True)
    decompress_structure(loaded)
    idx = str(getStructureBlockIndex(1, 1, 0, 0, 0))
    return list(loaded["structure"]["palette"]["default"]["block_position_data"][idx]["block_entity_data"]["Items"])


@pytest.mark.parametrize("format_version", [1, 2])
def test_vanilla_item_id_and_static_damage_translation(format_version: int):
    items = [
        TAG_Compound({"Slot": TAG_Byte(0), "id": TAG_String("minecraft:oak_door"), "count": TAG_Int(3)}),
        TAG_Compound({"Slot": TAG_Byte(1), "id": TAG_String("minecraft:red_bed"), "count": TAG_Int(1)}),
        TAG_Compound({"Slot": TAG_Byte(2), "id": TAG_String("minecraft:white_banner"), "count": TAG_Int(2)}),
        TAG_Compound({"Slot": TAG_Byte(3), "id": TAG_String("minecraft:shulker_box"), "count": TAG_Int(1)}),
        TAG_Compound({"Slot": TAG_Byte(4), "id": TAG_String("minecraft:spawner"), "count": TAG_Int(1)}),
        TAG_Compound({"Slot": TAG_Byte(5), "id": TAG_String("minecraft:short_grass"), "Count": TAG_Byte(16)}),
    ]

    out = convert_chest_items(items, format_version=format_version)
    by_slot = {it["Slot"].value: it for it in out}

    assert by_slot[0]["Name"].value == "minecraft:wooden_door"
    assert by_slot[0]["Damage"].value == 0
    assert by_slot[0]["Count"].value == 3
    assert "Block" not in by_slot[0]

    assert by_slot[1]["Name"].value == "minecraft:bed"
    assert by_slot[1]["Damage"].value == 14
    assert "Block" not in by_slot[1]

    assert by_slot[2]["Name"].value == "minecraft:banner"
    assert by_slot[2]["Damage"].value == 15
    assert "Block" not in by_slot[2]

    assert by_slot[3]["Name"].value == "minecraft:undyed_shulker_box"
    assert by_slot[3]["Block"]["name"].value == "minecraft:undyed_shulker_box"

    assert by_slot[4]["Name"].value == "minecraft:mob_spawner"
    assert by_slot[4]["Block"]["name"].value == "minecraft:mob_spawner"

    assert by_slot[5]["Name"].value == "minecraft:short_grass"
    assert by_slot[5]["Count"].value == 16
    assert by_slot[5]["Block"]["name"].value == "minecraft:short_grass"


def test_block_item_compound_uses_target_structure_version():
    items = [
        TAG_Compound({"Slot": TAG_Byte(0), "id": TAG_String("minecraft:oak_slab"), "count": TAG_Int(8)}),
        TAG_Compound({"Slot": TAG_Byte(1), "id": TAG_String("minecraft:chest"), "count": TAG_Int(2)}),
    ]
    out = convert_chest_items(items, structure_version="1.26.40.08")
    expected_ver = getVersion("1.26.40.08")

    slab_block = out[0]["Block"]
    assert slab_block["name"].value == "minecraft:oak_slab"
    assert slab_block["states"]["minecraft:vertical_half"].value == "bottom"
    assert slab_block["version"].value == expected_ver

    chest_block = out[1]["Block"]
    assert chest_block["name"].value == "minecraft:chest"
    assert chest_block["states"]["minecraft:cardinal_direction"].value == "south"
    assert chest_block["version"].value == expected_ver


def test_potions_and_tipped_arrows_modern_and_legacy():
    items = [
        TAG_Compound({"Slot": TAG_Byte(0), "id": TAG_String("minecraft:potion"), "count": TAG_Int(1)}),
        TAG_Compound({
            "Slot": TAG_Byte(1),
            "id": TAG_String("minecraft:potion"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:potion_contents": TAG_Compound({"potion": TAG_String("minecraft:strong_healing")}),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(2),
            "id": TAG_String("minecraft:splash_potion"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:potion_contents": TAG_Compound({"potion": TAG_String("minecraft:long_invisibility")}),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(3),
            "id": TAG_String("minecraft:lingering_potion"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:potion_contents": TAG_Compound({"potion": TAG_String("minecraft:strong_poison")}),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(4),
            "id": TAG_String("minecraft:tipped_arrow"),
            "count": TAG_Int(16),
            "components": TAG_Compound({
                "minecraft:potion_contents": TAG_Compound({"potion": TAG_String("minecraft:night_vision")}),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(5),
            "id": TAG_String("minecraft:tipped_arrow"),
            "Count": TAG_Byte(16),
            "tag": TAG_Compound({"Potion": TAG_String("minecraft:harming")}),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(6),
            "id": TAG_String("minecraft:potion"),
            "Count": TAG_Byte(1),
            "tag": TAG_Compound({"Potion": TAG_String("minecraft:awkward")}),
        }),
    ]

    out = convert_chest_items(items)
    by_slot = {it["Slot"].value: it for it in out}

    assert (by_slot[0]["Name"].value, by_slot[0]["Damage"].value) == ("minecraft:potion", 0)
    assert (by_slot[1]["Name"].value, by_slot[1]["Damage"].value) == ("minecraft:potion", 22)
    assert (by_slot[2]["Name"].value, by_slot[2]["Damage"].value) == ("minecraft:splash_potion", 8)
    assert (by_slot[3]["Name"].value, by_slot[3]["Damage"].value) == ("minecraft:lingering_potion", 27)
    assert (by_slot[4]["Name"].value, by_slot[4]["Damage"].value) == ("minecraft:arrow", 6)
    assert (by_slot[5]["Name"].value, by_slot[5]["Damage"].value) == ("minecraft:arrow", 24)
    assert (by_slot[6]["Name"].value, by_slot[6]["Damage"].value) == ("minecraft:potion", 4)


def test_goat_horns_and_suspicious_stew_modern_and_legacy():
    items = [
        TAG_Compound({"Slot": TAG_Byte(0), "id": TAG_String("minecraft:goat_horn"), "count": TAG_Int(1)}),
        TAG_Compound({
            "Slot": TAG_Byte(1),
            "id": TAG_String("minecraft:goat_horn"),
            "count": TAG_Int(1),
            "components": TAG_Compound({"minecraft:instrument": TAG_String("minecraft:dream_goat_horn")}),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(2),
            "id": TAG_String("minecraft:goat_horn"),
            "Count": TAG_Byte(1),
            "tag": TAG_Compound({"instrument": TAG_String("minecraft:sing_goat_horn")}),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(3),
            "id": TAG_String("minecraft:suspicious_stew"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:suspicious_stew_effects": TAG_List(TAG_Compound, [
                    TAG_Compound({"id": TAG_String("minecraft:regeneration"), "duration": TAG_Int(300)}),
                ]),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(4),
            "id": TAG_String("minecraft:suspicious_stew"),
            "Count": TAG_Byte(1),
            "tag": TAG_Compound({
                "Effects": TAG_List(TAG_Compound, [
                    TAG_Compound({"EffectId": TAG_Byte(15), "EffectDuration": TAG_Int(160)}),
                ]),
            }),
        }),
    ]

    out = convert_chest_items(items)
    by_slot = {it["Slot"].value: it for it in out}

    assert by_slot[0]["Damage"].value == 0
    assert by_slot[1]["Damage"].value == 7
    assert by_slot[2]["Damage"].value == 1
    assert by_slot[3]["Damage"].value == 8
    assert by_slot[4]["Damage"].value == 3


def test_unmapped_item_warnings_and_custom_namespace_passthrough():
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        custom_out = convert_chest_items([
            TAG_Compound({"Slot": TAG_Byte(0), "id": TAG_String("myaddon:ruby_sword"), "count": TAG_Int(1)}),
        ])
    assert len(caught) == 0
    assert custom_out[0]["Name"].value == "myaddon:ruby_sword"
    assert custom_out[0]["Damage"].value == 0

    with pytest.warns(UserWarning, match=r"item_test.*1 unmapped item\(s\).*minecraft:nonexistent_item") as record:
        unmapped_out = convert_chest_items([
            TAG_Compound({"Slot": TAG_Byte(0), "id": TAG_String("minecraft:nonexistent_item"), "count": TAG_Int(2)}),
            TAG_Compound({"Slot": TAG_Byte(1), "id": TAG_String("minecraft:nonexistent_item"), "count": TAG_Int(4)}),
        ])
    assert len(record) == 1
    assert unmapped_out[0]["Name"].value == "minecraft:nonexistent_item"
    assert unmapped_out[1]["Count"].value == 4
