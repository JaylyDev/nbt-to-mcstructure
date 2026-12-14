"""Tests for chest pairing, block entity metadata, and v1/v2 output."""
import io
import subprocess
import sys
from pathlib import Path
import pytest
from java_structures import getStructureBlockIndex, javaToBedrock
from pynbt import (
    NBTFile,
    TAG_Byte,
    TAG_Compound,
    TAG_Int,
    TAG_List,
    TAG_Long,
    TAG_String,
)
from structure_v2 import decompress_structure


def convert_and_load(nbt: NBTFile, format_version: int) -> NBTFile:
    converted, _ = javaToBedrock(nbt, "chest_test", {}, format_version=format_version)
    buf = io.BytesIO()
    converted.save(buf.write, True)
    buf.seek(0)
    loaded = NBTFile(buf, little_endian=True)
    decompress_structure(loaded)
    return loaded


def make_palette_entry(
    block_id: str,
    props: dict[str, str] | None = None,
    modern: bool = True,
) -> TAG_Compound:
    name_key = "id" if modern else "Name"
    props_key = "properties" if modern else "Properties"
    entry = {name_key: TAG_String(block_id)}
    if props is not None:
        entry[props_key] = TAG_Compound({k: TAG_String(v) for k, v in props.items()})
    return TAG_Compound(entry)


def make_item(slot: int, item_id: str, count: int, modern: bool = True) -> TAG_Compound:
    count_tag = TAG_Int(count) if modern else TAG_Byte(count)
    count_key = "count" if modern else "Count"
    return TAG_Compound({
        "Slot": TAG_Byte(slot),
        "id": TAG_String(item_id),
        count_key: count_tag,
    })


def make_chest_structure(
    size: tuple[int, int, int],
    entries: list[tuple[tuple[int, int, int], TAG_Compound, TAG_Compound | None]],
) -> NBTFile:
    palette = [e[1] for e in entries]
    blocks = []
    for state_idx, (pos, _, nbt_data) in enumerate(entries):
        block = {
            "pos": TAG_List(TAG_Int, [TAG_Int(pos[0]), TAG_Int(pos[1]), TAG_Int(pos[2])]),
            "state": TAG_Int(state_idx),
        }
        if nbt_data is not None:
            block["nbt"] = nbt_data
        blocks.append(TAG_Compound(block))
    return NBTFile(value={
        "size": TAG_List(TAG_Int, [TAG_Int(size[0]), TAG_Int(size[1]), TAG_Int(size[2])]),
        "palette": TAG_List(TAG_Compound, palette),
        "blocks": TAG_List(TAG_Compound, blocks),
        "entities": TAG_List(TAG_Compound, []),
    })


def be_at(mcstruct: NBTFile, size: tuple[int, int, int], pos: tuple[int, int, int]) -> TAG_Compound:
    idx = getStructureBlockIndex(size[1], size[2], pos[0], pos[1], pos[2])
    bpd = mcstruct["structure"]["palette"]["default"]["block_position_data"]
    return bpd[str(idx)]["block_entity_data"]


DOUBLE_FACINGS = [
    ("north", (0, 0, 0), (1, 0, 0)),
    ("south", (1, 0, 0), (0, 0, 0)),
    ("east", (0, 0, 0), (0, 0, 1)),
    ("west", (0, 0, 1), (0, 0, 0)),
]

CHEST_VARIANTS = [
    "minecraft:chest",
    "minecraft:trapped_chest",
    "minecraft:copper_chest",
    "minecraft:exposed_copper_chest",
    "minecraft:waxed_oxidized_copper_chest",
]


@pytest.mark.parametrize("format_version", [1, 2])
@pytest.mark.parametrize("chest_id", CHEST_VARIANTS)
@pytest.mark.parametrize("facing,left_pos,right_pos", DOUBLE_FACINGS)
def test_double_chest_pairing_all_facings_and_variants(
    format_version: int,
    chest_id: str,
    facing: str,
    left_pos: tuple[int, int, int],
    right_pos: tuple[int, int, int],
):
    size = (2, 1, 2)
    left_nbt = TAG_Compound({
        "id": TAG_String(chest_id),
        "Items": TAG_List(TAG_Compound, [make_item(2, "minecraft:diamond", 4)]),
    })
    right_nbt = TAG_Compound({
        "id": TAG_String(chest_id),
        "Items": TAG_List(TAG_Compound, [make_item(0, "minecraft:apple", 3)]),
    })
    nbt = make_chest_structure(size, [
        (left_pos, make_palette_entry(chest_id, {"facing": facing, "type": "left", "waterlogged": "false"}), left_nbt),
        (right_pos, make_palette_entry(chest_id, {"facing": facing, "type": "right", "waterlogged": "false"}), right_nbt),
    ])

    loaded = convert_and_load(nbt, format_version)
    left_be = be_at(loaded, size, left_pos)
    right_be = be_at(loaded, size, right_pos)

    assert left_be["id"].value == right_be["id"].value == "Chest"
    assert left_be["BlockEntityVersion"].value == right_be["BlockEntityVersion"].value == 0
    assert left_be["Findable"].value == right_be["Findable"].value == 0

    assert right_be["pairlead"].value == 1
    assert right_be["pairx"].value == left_pos[0]
    assert right_be["pairz"].value == left_pos[2]
    assert "forceunpair" not in right_be

    assert left_be["pairlead"].value == 0
    assert left_be["pairx"].value == right_pos[0]
    assert left_be["pairz"].value == right_pos[2]
    assert "forceunpair" not in left_be

    assert [(it["Slot"].value, it["Name"].value, it["Count"].value) for it in right_be["Items"]] == [
        (0, "minecraft:apple", 3)
    ]
    assert [(it["Slot"].value, it["Name"].value, it["Count"].value) for it in left_be["Items"]] == [
        (2, "minecraft:diamond", 4)
    ]


@pytest.mark.parametrize("format_version", [1, 2])
@pytest.mark.parametrize("modern", [True, False])
def test_adjacent_single_chests_forceunpair_and_waterlogged(format_version: int, modern: bool):
    size = (2, 1, 1)
    nbt = make_chest_structure(size, [
        (
            (0, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "north", "type": "single", "waterlogged": "true"}, modern),
            TAG_Compound({"id": TAG_String("minecraft:chest"), "Items": TAG_List(TAG_Compound, [make_item(0, "minecraft:emerald", 2, modern)])}),
        ),
        (
            (1, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "north", "type": "single", "waterlogged": "false"}, modern),
            None,
        ),
    ])

    loaded = convert_and_load(nbt, format_version)
    be0 = be_at(loaded, size, (0, 0, 0))
    be1 = be_at(loaded, size, (1, 0, 0))

    for be in (be0, be1):
        assert be["forceunpair"].value == 1
        assert "pairx" not in be
        assert "pairz" not in be
        assert "pairlead" not in be
        assert be["Findable"].value == 0

    assert len(be0["Items"]) == 1
    assert len(be1["Items"]) == 0
    assert len(loaded["structure"]["block_indices"]) == 2


@pytest.mark.parametrize("format_version", [1, 2])
@pytest.mark.parametrize("orphan_type", ["left", "right"])
def test_orphan_boundary_half_omits_pairing_tags(format_version: int, orphan_type: str):
    size = (1, 1, 1)
    nbt = make_chest_structure(size, [
        (
            (0, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "north", "type": orphan_type, "waterlogged": "false"}),
            TAG_Compound({"id": TAG_String("minecraft:chest"), "Items": TAG_List(TAG_Compound, [make_item(0, "minecraft:gold_ingot", 5)])}),
        ),
    ])

    loaded = convert_and_load(nbt, format_version)
    be = be_at(loaded, size, (0, 0, 0))

    assert be["forceunpair"].value == 1
    assert "pairx" not in be
    assert "pairz" not in be
    assert "pairlead" not in be
    assert len(be["Items"]) == 1


@pytest.mark.parametrize("format_version", [1, 2])
def test_mismatched_adjacent_halves_do_not_pair(format_version: int):
    size = (2, 1, 1)
    nbt = make_chest_structure(size, [
        (
            (0, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "north", "type": "left", "waterlogged": "false"}),
            TAG_Compound({"id": TAG_String("minecraft:chest"), "Items": TAG_List(TAG_Compound, [])}),
        ),
        (
            (1, 0, 0),
            make_palette_entry("minecraft:trapped_chest", {"facing": "north", "type": "right", "waterlogged": "false"}),
            TAG_Compound({"id": TAG_String("minecraft:trapped_chest"), "Items": TAG_List(TAG_Compound, [])}),
        ),
    ])

    loaded = convert_and_load(nbt, format_version)
    be0 = be_at(loaded, size, (0, 0, 0))
    be1 = be_at(loaded, size, (1, 0, 0))

    for be in (be0, be1):
        assert be["forceunpair"].value == 1
        assert "pairx" not in be
        assert "pairz" not in be
        assert "pairlead" not in be


@pytest.mark.parametrize("format_version", [1, 2])
def test_custom_name_and_loot_table_with_seed(format_version: int):
    size = (4, 1, 1)
    nbt = make_chest_structure(size, [
        (
            (0, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "north", "type": "left", "waterlogged": "false"}),
            TAG_Compound({
                "id": TAG_String("minecraft:chest"),
                "CustomName": TAG_Compound({"color": TAG_String("aqua"), "text": TAG_String("Double Vault")}),
                "Items": TAG_List(TAG_Compound, []),
            }),
        ),
        (
            (1, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "north", "type": "right", "waterlogged": "false"}),
            TAG_Compound({
                "id": TAG_String("minecraft:chest"),
                "CustomName": TAG_Compound({"color": TAG_String("aqua"), "text": TAG_String("Double Vault")}),
                "Items": TAG_List(TAG_Compound, []),
            }),
        ),
        (
            (2, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "south", "type": "single", "waterlogged": "false"}),
            TAG_Compound({
                "id": TAG_String("minecraft:chest"),
                "CustomName": TAG_Compound({"color": TAG_String("gold"), "text": TAG_String("Treasure"), "bold": TAG_Byte(1)}),
                "Items": TAG_List(TAG_Compound, []),
            }),
        ),
        (
            (3, 0, 0),
            make_palette_entry("minecraft:chest", {"facing": "west", "type": "single", "waterlogged": "false"}),
            TAG_Compound({
                "id": TAG_String("minecraft:chest"),
                "LootTable": TAG_String("minecraft:chests/simple_dungeon"),
                "LootTableSeed": TAG_Long(9000000000000),
            }),
        ),
    ])

    loaded = convert_and_load(nbt, format_version)
    be_left = be_at(loaded, size, (0, 0, 0))
    be_right = be_at(loaded, size, (1, 0, 0))
    be_single = be_at(loaded, size, (2, 0, 0))
    be_loot = be_at(loaded, size, (3, 0, 0))

    assert be_right["CustomName"].value == "§bDouble Vault"
    assert "CustomName" not in be_left
    assert be_single["CustomName"].value == "§6§lTreasure"
    assert be_loot["LootTable"].value == "loot_tables/chests/simple_dungeon.json"
    assert isinstance(be_loot["LootTableSeed"], TAG_Int)
    assert "Items" not in be_loot


def _decompressed_nbt_bytes(path: Path) -> bytes:
    with open(path, "rb") as handle:
        mcstruct = NBTFile(handle, little_endian=True)
    decompress_structure(mcstruct)
    buf = io.BytesIO()
    mcstruct.save(buf.write, True)
    return buf.getvalue()


def test_chest_fixture_artifacts_match_expected(cli_dir: Path):
    root = Path(__file__).parents[2]
    subprocess.run(
        [sys.executable, str(root / "cli" / "__main__.py"), "--delete-nbt-files", "false"],
        cwd=cli_dir,
        check=True,
    )
    expected_files = sorted((cli_dir / "expected").glob("*.mcstructure"))
    assert len(expected_files) == 4
    for expected in expected_files:
        actual = cli_dir / "structures" / expected.name
        assert actual.is_file(), f"Missing converted artifact for {expected.name}"
        assert _decompressed_nbt_bytes(actual) == _decompressed_nbt_bytes(expected), expected.name
