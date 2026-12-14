"""Tests for Java-to-Bedrock item ID, Block tag, aux Damage, warnings, and custom items."""
import gzip
import io
import json
import subprocess
import sys
import warnings
from pathlib import Path
import pytest
from java_structures import MC_VERSION, getStructureBlockIndex, getVersion, javaToBedrock
from pynbt import (
    NBTFile,
    TAG_Byte,
    TAG_Compound,
    TAG_Int,
    TAG_Int_Array,
    TAG_List,
    TAG_Short,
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


@pytest.mark.parametrize("format_version", [1, 2])
def test_gear_durability_enchants_display_trim_dyed_and_permissions_modern(format_version: int):
    items = [
        TAG_Compound({
            "Slot": TAG_Byte(0),
            "id": TAG_String("minecraft:diamond_sword"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:damage": TAG_Int(500),
                "minecraft:repair_cost": TAG_Int(3),
                "minecraft:unbreakable": TAG_Compound({}),
                "minecraft:custom_name": TAG_Compound({
                    "color": TAG_String("gold"),
                    "text": TAG_String("Excalibur"),
                    "bold": TAG_Byte(1),
                    "italic": TAG_Byte(0),
                }),
                "minecraft:lore": TAG_List(TAG_Compound, [
                    TAG_Compound({"color": TAG_String("aqua"), "text": TAG_String("Forged in Java")}),
                    TAG_Compound({"": TAG_String("Line 2")}),
                ]),
                "minecraft:enchantments": TAG_Compound({
                    "minecraft:sharpness": TAG_Int(5),
                    "minecraft:sweeping_edge": TAG_Int(3),
                }),
                "minecraft:can_break": TAG_Compound({
                    "blocks": TAG_List(TAG_String, [TAG_String("minecraft:oak_planks")]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(1),
            "id": TAG_String("minecraft:leather_chestplate"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:dyed_color": TAG_Int(0x3366CC),
                "minecraft:trim": TAG_Compound({
                    "material": TAG_String("minecraft:gold"),
                    "pattern": TAG_String("minecraft:silence"),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(2),
            "id": TAG_String("minecraft:stone"),
            "count": TAG_Int(16),
            "components": TAG_Compound({
                "minecraft:can_place_on": TAG_Compound({
                    "blocks": TAG_List(TAG_String, [TAG_String("minecraft:diamond_block")]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(3),
            "id": TAG_String("minecraft:enchanted_book"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:stored_enchantments": TAG_Compound({
                    "minecraft:mending": TAG_Int(1),
                    "minecraft:unbreaking": TAG_Int(3),
                }),
            }),
        }),
    ]

    out = convert_chest_items(items, format_version=format_version)
    by_slot = {it["Slot"].value: it for it in out}

    sword = by_slot[0]
    assert [t.value for t in sword["CanDestroy"]] == ["minecraft:oak_planks"]
    assert sword["tag"]["Damage"].value == 500
    assert sword["tag"]["RepairCost"].value == 3
    assert sword["tag"]["Unbreakable"].value == 1
    assert sword["tag"]["display"]["Name"].value == "§6§lExcalibur"
    assert [t.value for t in sword["tag"]["display"]["Lore"]] == ["§bForged in Java", "Line 2"]
    assert [(e["id"].value, e["lvl"].value) for e in sword["tag"]["ench"]] == [(9, 5)]

    tunic = by_slot[1]
    assert tunic["tag"]["customColor"].value == -13408564
    assert tunic["tag"]["Trim"]["Material"].value == "gold"
    assert tunic["tag"]["Trim"]["Pattern"].value == "silence"

    stone = by_slot[2]
    assert [t.value for t in stone["CanPlaceOn"]] == ["minecraft:diamond_block"]

    book = by_slot[3]
    assert {(e["id"].value, e["lvl"].value) for e in book["tag"]["ench"]} == {(26, 1), (17, 3)}


def test_containers_books_fireworks_banners_and_shields_modern():
    items = [
        TAG_Compound({
            "Slot": TAG_Byte(0),
            "id": TAG_String("minecraft:red_shulker_box"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:container": TAG_List(TAG_Compound, [
                    TAG_Compound({
                        "slot": TAG_Int(1),
                        "item": TAG_Compound({
                            "id": TAG_String("minecraft:iron_sword"),
                            "components": TAG_Compound({
                                "minecraft:custom_name": TAG_String("Nested"),
                                "minecraft:enchantments": TAG_Compound({"minecraft:smite": TAG_Int(3)}),
                            }),
                        }),
                    }),
                ]),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(1),
            "id": TAG_String("minecraft:bundle"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:bundle_contents": TAG_List(TAG_Compound, [
                    TAG_Compound({"id": TAG_String("minecraft:emerald"), "count": TAG_Int(5)}),
                ]),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(2),
            "id": TAG_String("minecraft:written_book"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:written_book_content": TAG_Compound({
                    "title": TAG_Compound({"raw": TAG_String("Guide")}),
                    "author": TAG_String("Steve"),
                    "generation": TAG_Int(1),
                    "pages": TAG_List(TAG_Compound, [
                        TAG_Compound({"raw": TAG_Compound({"color": TAG_String("red"), "text": TAG_String("Page 1")})}),
                    ]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(3),
            "id": TAG_String("minecraft:writable_book"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:writable_book_content": TAG_Compound({
                    "pages": TAG_List(TAG_Compound, [TAG_Compound({"raw": TAG_String("Draft")})]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(4),
            "id": TAG_String("minecraft:firework_rocket"),
            "count": TAG_Int(8),
            "components": TAG_Compound({
                "minecraft:fireworks": TAG_Compound({
                    "flight_duration": TAG_Byte(2),
                    "explosions": TAG_List(TAG_Compound, [
                        TAG_Compound({
                            "shape": TAG_String("large_ball"),
                            "colors": TAG_List(TAG_Int, [TAG_Int(0xFF0000), TAG_Int(0x0000FF)]),
                            "fade_colors": TAG_List(TAG_Int, [TAG_Int(0xFFFFFF)]),
                            "has_trail": TAG_Byte(1),
                            "has_twinkle": TAG_Byte(1),
                        }),
                    ]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(5),
            "id": TAG_String("minecraft:firework_star"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:firework_explosion": TAG_Compound({
                    "shape": TAG_String("creeper"),
                    "colors": TAG_List(TAG_Int, [TAG_Int(0x00FF00)]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(6),
            "id": TAG_String("minecraft:white_banner"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:banner_patterns": TAG_List(TAG_Compound, [
                    TAG_Compound({"color": TAG_String("black"), "pattern": TAG_String("minecraft:skull")}),
                ]),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(7),
            "id": TAG_String("minecraft:shield"),
            "count": TAG_Int(1),
            "components": TAG_Compound({
                "minecraft:damage": TAG_Int(12),
                "minecraft:base_color": TAG_String("blue"),
                "minecraft:banner_patterns": TAG_List(TAG_Compound, [
                    TAG_Compound({"color": TAG_String("yellow"), "pattern": TAG_String("minecraft:creeper")}),
                ]),
            }),
        }),
    ]

    out = convert_chest_items(items)
    by_slot = {it["Slot"].value: it for it in out}

    shulker_inner = by_slot[0]["tag"]["Items"][0]
    assert shulker_inner["Slot"].value == 1
    assert shulker_inner["Count"].value == 1
    assert shulker_inner["tag"]["display"]["Name"].value == "Nested"
    assert shulker_inner["tag"]["ench"][0]["id"].value == 10

    bundle_inner = by_slot[1]["tag"]["storage_item_component_content"][0]
    assert (bundle_inner["Slot"].value, bundle_inner["Name"].value, bundle_inner["Count"].value) == (0, "minecraft:emerald", 5)

    wbook = by_slot[2]["tag"]
    assert (wbook["title"].value, wbook["author"].value, wbook["generation"].value) == ("Guide", "Steve", 1)
    assert wbook["pages"][0]["text"].value == "§cPage 1"

    wrbook = by_slot[3]["tag"]
    assert wrbook["pages"][0]["text"].value == "Draft"

    fw = by_slot[4]["tag"]["Fireworks"]
    assert fw["Flight"].value == 2
    ex = fw["Explosions"][0]
    assert list(ex["FireworkColor"].value) == [1, 4]
    assert list(ex["FireworkFade"].value) == [15]
    assert (ex["FireworkType"].value, ex["FireworkTrail"].value, ex["FireworkFlicker"].value) == (1, 1, 1)

    star = by_slot[5]["tag"]["FireworksItem"]
    assert star["FireworkType"].value == 3
    assert list(star["FireworkColor"].value) == [10]

    banner = by_slot[6]
    assert banner["Damage"].value == 15
    assert banner["tag"]["Type"].value == 0
    assert (banner["tag"]["Patterns"][0]["Color"].value, banner["tag"]["Patterns"][0]["Pattern"].value) == (0, "sku")

    shield = by_slot[7]["tag"]
    assert shield["Damage"].value == 12
    assert shield["Base"].value == 4
    assert (shield["Patterns"][0]["Color"].value, shield["Patterns"][0]["Pattern"].value) == (11, "cre")


def test_legacy_pre_1_20_5_tag_conversion():
    items = [
        TAG_Compound({
            "Slot": TAG_Byte(0),
            "id": TAG_String("minecraft:diamond_sword"),
            "Count": TAG_Byte(1),
            "tag": TAG_Compound({
                "Damage": TAG_Int(250),
                "RepairCost": TAG_Int(3),
                "Unbreakable": TAG_Byte(1),
                "Enchantments": TAG_List(TAG_Compound, [
                    TAG_Compound({"id": TAG_String("minecraft:sharpness"), "lvl": TAG_Short(5)}),
                ]),
                "display": TAG_Compound({
                    "Name": TAG_String('{"text":"Legacy","color":"gold","bold":true}'),
                    "Lore": TAG_List(TAG_String, [TAG_String('{"text":"Lore 1","color":"aqua"}')]),
                }),
                "CanDestroy": TAG_List(TAG_String, [TAG_String("minecraft:stone")]),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(1),
            "id": TAG_String("minecraft:leather_chestplate"),
            "Count": TAG_Byte(1),
            "tag": TAG_Compound({
                "display": TAG_Compound({"color": TAG_Int(0xFF0000)}),
                "Trim": TAG_Compound({"material": TAG_String("minecraft:diamond"), "pattern": TAG_String("minecraft:ward")}),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(2),
            "id": TAG_String("minecraft:firework_rocket"),
            "Count": TAG_Byte(4),
            "tag": TAG_Compound({
                "Fireworks": TAG_Compound({
                    "Flight": TAG_Byte(1),
                    "Explosions": TAG_List(TAG_Compound, [
                        TAG_Compound({
                            "Type": TAG_Byte(2),
                            "Colors": TAG_Int_Array([0xFFFF00]),
                            "FadeColors": TAG_Int_Array([0x00FF00]),
                            "Trail": TAG_Byte(1),
                            "Flicker": TAG_Byte(0),
                        }),
                    ]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(3),
            "id": TAG_String("minecraft:shield"),
            "Count": TAG_Byte(1),
            "tag": TAG_Compound({
                "BlockEntityTag": TAG_Compound({
                    "Base": TAG_Int(11),
                    "Patterns": TAG_List(TAG_Compound, [
                        TAG_Compound({"Pattern": TAG_String("cre"), "Color": TAG_Int(4)}),
                    ]),
                }),
            }),
        }),
        TAG_Compound({
            "Slot": TAG_Byte(4),
            "id": TAG_String("minecraft:red_shulker_box"),
            "Count": TAG_Byte(1),
            "tag": TAG_Compound({
                "BlockEntityTag": TAG_Compound({
                    "Items": TAG_List(TAG_Compound, [
                        TAG_Compound({"Slot": TAG_Byte(0), "id": TAG_String("minecraft:diamond"), "Count": TAG_Byte(64)}),
                    ]),
                }),
            }),
        }),
    ]

    out = convert_chest_items(items)
    by_slot = {it["Slot"].value: it for it in out}

    assert [t.value for t in by_slot[0]["CanDestroy"]] == ["minecraft:stone"]
    assert by_slot[0]["tag"]["display"]["Name"].value == "§6§lLegacy"
    assert [t.value for t in by_slot[0]["tag"]["display"]["Lore"]] == ["§bLore 1"]
    assert by_slot[0]["tag"]["ench"][0]["id"].value == 9

    assert by_slot[1]["tag"]["customColor"].value == -65536
    assert by_slot[1]["tag"]["Trim"]["Material"].value == "diamond"
    assert by_slot[1]["tag"]["Trim"]["Pattern"].value == "ward"

    ex = by_slot[2]["tag"]["Fireworks"]["Explosions"][0]
    assert list(ex["FireworkColor"].value) == [11]
    assert list(ex["FireworkFade"].value) == [10]
    assert ex["FireworkType"].value == 2

    assert by_slot[3]["tag"]["Base"].value == 4
    assert by_slot[3]["tag"]["Patterns"][0]["Color"].value == 11

    assert by_slot[4]["tag"]["Items"][0]["Name"].value == "minecraft:diamond"
    assert by_slot[4]["tag"]["Items"][0]["Count"].value == 64


def test_regolith_filter_is_synced_and_converts_chests_and_items(tmp_path: Path):
    root = Path(__file__).parents[2]
    cli_dir = root / "cli"
    filter_dir = root / "nbt-to-mcstructure"

    for src in list((cli_dir / "data").glob("*.json")) + list(cli_dir.glob("*.py")):
        synced = filter_dir / src.name
        assert synced.is_file(), f"Missing synced file {synced.name}"
        assert synced.read_bytes() == src.read_bytes(), f"Out-of-sync file {synced.name}"

    bp_structs = tmp_path / "BP" / "structures"
    bp_structs.mkdir(parents=True)
    settings_dir = tmp_path / "data" / "nbt-to-mcstructure"
    settings_dir.mkdir(parents=True)
    (settings_dir / "settings.json").write_text(json.dumps({"delete_nbt_files": False}), encoding="utf-8")

    nbt = NBTFile(value={
        "size": TAG_List(TAG_Int, [TAG_Int(2), TAG_Int(1), TAG_Int(1)]),
        "palette": TAG_List(TAG_Compound, [
            TAG_Compound({
                "id": TAG_String("minecraft:chest"),
                "properties": TAG_Compound({
                    "facing": TAG_String("north"),
                    "type": TAG_String("left"),
                    "waterlogged": TAG_String("false"),
                }),
            }),
            TAG_Compound({
                "id": TAG_String("minecraft:chest"),
                "properties": TAG_Compound({
                    "facing": TAG_String("north"),
                    "type": TAG_String("right"),
                    "waterlogged": TAG_String("false"),
                }),
            }),
        ]),
        "blocks": TAG_List(TAG_Compound, [
            TAG_Compound({
                "pos": TAG_List(TAG_Int, [TAG_Int(0), TAG_Int(0), TAG_Int(0)]),
                "state": TAG_Int(0),
                "nbt": TAG_Compound({
                    "id": TAG_String("minecraft:chest"),
                    "Items": TAG_List(TAG_Compound, [
                        TAG_Compound({
                            "Slot": TAG_Byte(0),
                            "id": TAG_String("minecraft:potion"),
                            "count": TAG_Int(1),
                            "components": TAG_Compound({
                                "minecraft:potion_contents": TAG_Compound({"potion": TAG_String("minecraft:strong_healing")}),
                            }),
                        }),
                    ]),
                }),
            }),
            TAG_Compound({
                "pos": TAG_List(TAG_Int, [TAG_Int(1), TAG_Int(0), TAG_Int(0)]),
                "state": TAG_Int(1),
                "nbt": TAG_Compound({
                    "id": TAG_String("minecraft:chest"),
                    "Items": TAG_List(TAG_Compound, [
                        TAG_Compound({
                            "Slot": TAG_Byte(0),
                            "id": TAG_String("minecraft:diamond_sword"),
                            "count": TAG_Int(1),
                            "components": TAG_Compound({
                                "minecraft:enchantments": TAG_Compound({"minecraft:sharpness": TAG_Int(5)}),
                            }),
                        }),
                    ]),
                }),
            }),
        ]),
        "entities": TAG_List(TAG_Compound, []),
    })
    class _DualWriter:
        def __init__(self, target):
            self.write = target.write

        def __call__(self, data: bytes):
            self.write(data)

    with gzip.open(bp_structs / "double_test.nbt", "wb") as handle:
        nbt.save(_DualWriter(handle), False)

    subprocess.run([sys.executable, str(filter_dir / "__main__.py")], cwd=tmp_path, check=True)

    with open(bp_structs / "double_test.mcstructure", "rb") as handle:
        loaded = NBTFile(handle, little_endian=True)
    decompress_structure(loaded)
    bpd = loaded["structure"]["palette"]["default"]["block_position_data"]
    left_be = bpd["0"]["block_entity_data"]
    right_be = bpd["1"]["block_entity_data"]
    assert (left_be["pairlead"].value, left_be["pairx"].value, left_be["pairz"].value) == (0, 1, 0)
    assert (right_be["pairlead"].value, right_be["pairx"].value, right_be["pairz"].value) == (1, 0, 0)
    assert (left_be["Items"][0]["Name"].value, left_be["Items"][0]["Damage"].value) == ("minecraft:potion", 22)
    assert right_be["Items"][0]["tag"]["ench"][0]["id"].value == 9


def _decompressed_nbt_bytes(path: Path) -> bytes:
    with open(path, "rb") as handle:
        mcstruct = NBTFile(handle, little_endian=True)
    decompress_structure(mcstruct)
    buf = io.BytesIO()
    mcstruct.save(buf.write, True)
    return buf.getvalue()


def test_item_fixture_artifacts_match_expected(cli_dir: Path):
    root = Path(__file__).parents[2]
    subprocess.run(
        [sys.executable, str(root / "cli" / "__main__.py"), "--delete-nbt-files", "false"],
        cwd=cli_dir,
        check=True,
    )
    expected_files = sorted((cli_dir / "expected").glob("*.mcstructure"))
    assert len(expected_files) == 3
    for expected in expected_files:
        actual = cli_dir / "structures" / expected.name
        assert actual.is_file(), f"Missing converted artifact for {expected.name}"
        assert _decompressed_nbt_bytes(actual) == _decompressed_nbt_bytes(expected), expected.name
