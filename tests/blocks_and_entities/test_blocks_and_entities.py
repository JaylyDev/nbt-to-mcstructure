"""Tests comparing CLI V1 and V2 conversions against Minecraft-generated .mcstructure samples."""
import json
import subprocess
import sys
import warnings
from pathlib import Path

import pytest
from java_structures import getStructureBlockIndex, javaToBedrock
from pynbt import NBTFile, TAG_Compound, TAG_Int, TAG_Int_Array, TAG_List, TAG_String
from structure_v2 import decompress_structure

ROOT = Path(__file__).parents[2]
SAMPLE_NAMES = [
    "plain_blocks",
    "stateful_waterlogged",
    "containers_and_furnaces",
    "block_entities",
    "with_entities",
]


def load_mcstructure(path: Path) -> NBTFile:
    with open(path, "rb") as handle:
        mcstruct = NBTFile(handle, little_endian=True)
    decompress_structure(mcstruct)
    return mcstruct


def layer_values(mcstruct: NBTFile, layer: int) -> list[int]:
    arr = mcstruct["structure"]["block_indices"][layer]
    if isinstance(arr, TAG_Int_Array):
        return list(arr.value)
    return [tag.value for tag in arr]


def block_at(mcstruct: NBTFile, index: int, layer: int = 0) -> TAG_Compound | None:
    palette_idx = layer_values(mcstruct, layer)[index]
    if palette_idx == -1:
        return None
    return mcstruct["structure"]["palette"]["default"]["block_palette"][palette_idx]


def run_cli_on_samples(cli_dir: Path, format_version: int) -> None:
    settings = {
        "format_version": format_version,
        "structure_version": "1.26.40.08" if format_version == 1 else "1.26.70.26",
        "delete_nbt_files": False,
    }
    (cli_dir / "settings.json").write_text(json.dumps(settings), encoding="utf-8")
    subprocess.run([sys.executable, ROOT / "cli" / "__main__.py"], cwd=cli_dir, check=True)


@pytest.mark.parametrize("format_version", [1, 2])
def test_structure_format_matches_mc_generated_samples(cli_dir: Path, format_version: int):
    run_cli_on_samples(cli_dir, format_version)
    expected_dir = cli_dir / "expected" / f"v{format_version}"

    for name in SAMPLE_NAMES:
        actual = load_mcstructure(cli_dir / "structures" / f"{name}.mcstructure")
        expected = load_mcstructure(expected_dir / f"{name}.mcstructure")

        assert actual["format_version"].value == expected["format_version"].value == format_version, name
        if format_version == 2:
            # CLI output is zlib-compressed by default; MC-generated fixtures are not.
            assert actual["compression"].value == 1, name
            assert expected["compression"].value == 0, name
        else:
            assert "compression" not in actual, name
        assert [t.value for t in actual["size"]] == [t.value for t in expected["size"]], name
        assert actual["structure"]["block_indices"].type_ is expected["structure"]["block_indices"].type_, name
        assert len(actual["structure"]["block_indices"]) == len(expected["structure"]["block_indices"]), name


@pytest.mark.parametrize("format_version", [1, 2])
def test_plain_blocks_and_unassigned_voxels(cli_dir: Path, format_version: int):
    run_cli_on_samples(cli_dir, format_version)
    actual = load_mcstructure(cli_dir / "structures" / "plain_blocks.mcstructure")
    expected = load_mcstructure(cli_dir / "expected" / f"v{format_version}" / "plain_blocks.mcstructure")

    # Omitted voxel (0, 0, 1) stays -1; all placed blocks match the MC-generated structure
    omitted_idx = getStructureBlockIndex(2, 2, 0, 0, 1)
    assert block_at(actual, omitted_idx) is None

    for idx in range(12):
        actual_block = block_at(actual, idx)
        if actual_block is not None:
            expected_block = block_at(expected, idx)
            assert expected_block is not None
            assert actual_block["name"].value == expected_block["name"].value

    assert len(actual["structure"]["palette"]["default"]["block_position_data"]) == 0


def make_nbt(*names: str) -> NBTFile:
    return NBTFile(value={
        "size": TAG_List(TAG_Int, [TAG_Int(len(names)), TAG_Int(1), TAG_Int(1)]),
        "palette": TAG_List(TAG_Compound, [TAG_Compound({"Name": TAG_String(n)}) for n in names]),
        "blocks": TAG_List(TAG_Compound, [
            TAG_Compound({"pos": TAG_List(TAG_Int, [TAG_Int(i), TAG_Int(0), TAG_Int(0)]), "state": TAG_Int(i)})
            for i in range(len(names))
        ]),
        "entities": TAG_List(TAG_Compound, []),
    })


@pytest.mark.parametrize("format_version", [1, 2])
def test_unknown_custom_block_falls_back_to_unassigned(format_version: int):
    nbt = make_nbt("modid:unknown_block")
    with pytest.warns(UserWarning, match=r"unknown.*1 unmapped block\(s\).*modid:unknown_block\[\]") as record:
        converted, _ = javaToBedrock(nbt, "unknown", {}, format_version=format_version)
    assert len(record) == 1
    decompress_structure(converted)
    assert len(converted["structure"]["palette"]["default"]["block_palette"]) == 0
    assert list(converted["structure"]["block_indices"][0].value) == [-1]


def test_unmapped_block_warnings():
    with pytest.warns(UserWarning, match=r"multi.*2 unmapped block\(s\).*modid:a\[\], minecraft:nonexistent\[\]") as record:
        javaToBedrock(make_nbt("modid:a", "modid:a", "minecraft:nonexistent"), "multi", {})
    assert len(record) == 1

    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        javaToBedrock(make_nbt("modid:a"), "kept", {}, custom_blocks=True)
        javaToBedrock(make_nbt("modid:a"), "mapped", {"modid:a": "minecraft:stone"})
    assert len(caught) == 0

    with pytest.warns(UserWarning, match=r"vanilla_unknown.*1 unmapped block\(s\).*minecraft:nonexistent\[\]") as record:
        javaToBedrock(make_nbt("minecraft:nonexistent"), "vanilla_unknown", {}, custom_blocks=True)
    assert len(record) == 1


@pytest.mark.parametrize("format_version", [1, 2])
def test_stateful_and_waterlogged_blocks(cli_dir: Path, format_version: int):
    run_cli_on_samples(cli_dir, format_version)
    actual = load_mcstructure(cli_dir / "structures" / "stateful_waterlogged.mcstructure")
    expected = load_mcstructure(cli_dir / "expected" / f"v{format_version}" / "stateful_waterlogged.mcstructure")

    assert len(actual["structure"]["block_indices"]) == len(expected["structure"]["block_indices"]) == 2
    for idx in range(8):
        ab = block_at(actual, idx, layer=0)
        eb = block_at(expected, idx, layer=0)
        assert ab is not None and eb is not None
        assert ab["name"].value == eb["name"].value
        for state_name, state_tag in ab["states"].items():
            assert eb["states"][state_name].value == state_tag.value

        aw = block_at(actual, idx, layer=1)
        ew = block_at(expected, idx, layer=1)
        if ew is None:
            assert aw is None
        else:
            assert aw is not None
            assert aw["name"].value == ew["name"].value == "minecraft:water"


@pytest.mark.parametrize("format_version", [1, 2])
def test_containers_brewing_stand_and_furnaces(cli_dir: Path, format_version: int):
    run_cli_on_samples(cli_dir, format_version)
    actual = load_mcstructure(cli_dir / "structures" / "containers_and_furnaces.mcstructure")
    expected = load_mcstructure(cli_dir / "expected" / f"v{format_version}" / "containers_and_furnaces.mcstructure")

    actual_bpd = actual["structure"]["palette"]["default"]["block_position_data"]
    expected_bpd = expected["structure"]["palette"]["default"]["block_position_data"]
    assert set(actual_bpd.keys()) == set(expected_bpd.keys())

    for key in expected_bpd.keys():
        a_data = actual_bpd[key]["block_entity_data"]
        e_data = expected_bpd[key]["block_entity_data"]
        assert a_data["id"].value == e_data["id"].value
        if "Items" in a_data:
            a_items = [(it["Slot"].value, it["Name"].value, it["Count"].value) for it in a_data["Items"]]
            e_items = [(it["Slot"].value, it["Name"].value, it["Count"].value) for it in e_data["Items"]]
            assert a_items == e_items

    # Verify LootTable and furnace burn/cook metadata on converted output
    trapped = actual_bpd[str(getStructureBlockIndex(1, 1, 1, 0, 0))]["block_entity_data"]
    assert trapped["LootTable"].value == "loot_tables/chests/simple_dungeon.json"

    furnace = actual_bpd[str(getStructureBlockIndex(1, 1, 4, 0, 0))]["block_entity_data"]
    assert furnace["BurnTime"].value == 200
    assert furnace["CookTime"].value == 50
    assert furnace["BurnDuration"].value == 200

    blast = actual_bpd[str(getStructureBlockIndex(1, 1, 5, 0, 0))]["block_entity_data"]
    assert blast["BurnTime"].value == 120
    assert blast["CookTime"].value == 30
    assert blast["BurnDuration"].value == 160

    smoker = actual_bpd[str(getStructureBlockIndex(1, 1, 6, 0, 0))]["block_entity_data"]
    assert smoker["BurnTime"].value == 80
    assert smoker["CookTime"].value == 20
    assert smoker["BurnDuration"].value == 100


@pytest.mark.parametrize("format_version", [1, 2])
def test_all_other_block_entities(cli_dir: Path, format_version: int):
    run_cli_on_samples(cli_dir, format_version)
    actual = load_mcstructure(cli_dir / "structures" / "block_entities.mcstructure")
    expected = load_mcstructure(cli_dir / "expected" / f"v{format_version}" / "block_entities.mcstructure")

    actual_bpd = actual["structure"]["palette"]["default"]["block_position_data"]
    expected_bpd = expected["structure"]["palette"]["default"]["block_position_data"]
    assert set(actual_bpd.keys()) == set(expected_bpd.keys())

    for key in expected_bpd.keys():
        a_data = actual_bpd[key]["block_entity_data"]
        e_data = expected_bpd[key]["block_entity_data"]
        assert a_data["id"].value == e_data["id"].value

        match a_data["id"].value:
            case "CommandBlock":
                for field in ("Command", "CustomName", "LPCommandMode", "conditionalMode", "auto"):
                    assert a_data[field].value == e_data[field].value, (key, field)
            case "Bed":
                assert a_data["color"].value == e_data["color"].value
            case "FlowerPot":
                assert a_data["PlantBlock"]["name"].value == e_data["PlantBlock"]["name"].value
            case "Banner":
                assert a_data["Base"].value == e_data["Base"].value
                a_patterns = [(p["Pattern"].value, p["Color"].value) for p in a_data.get("Patterns", [])]
                e_patterns = [(p["Pattern"].value, p["Color"].value) for p in e_data.get("Patterns", [])]
                assert a_patterns == e_patterns
            case "JigsawBlock":
                for field in ("name", "target", "final_state", "joint", "selection_priority", "placement_priority", "target_pool"):
                    assert a_data[field].value == e_data[field].value, (key, field)
            case "MobSpawner":
                assert a_data["EntityIdentifier"].value == e_data["EntityIdentifier"].value
            case "Skull":
                assert a_data["Rotation"].value == e_data["Rotation"].value
            case "StructureBlock":
                for field in ("structureName", "xStructureOffset", "yStructureOffset", "zStructureOffset", "xStructureSize", "yStructureSize", "zStructureSize"):
                    assert a_data[field].value == e_data[field].value, (key, field)


@pytest.mark.parametrize("format_version", [1, 2])
def test_structure_with_entities(cli_dir: Path, format_version: int):
    run_cli_on_samples(cli_dir, format_version)
    actual = load_mcstructure(cli_dir / "structures" / "with_entities.mcstructure")
    expected = load_mcstructure(cli_dir / "expected" / f"v{format_version}" / "with_entities.mcstructure")

    assert actual["format_version"].value == expected["format_version"].value == format_version
    assert isinstance(actual["structure"]["entities"], TAG_List)
    assert actual["structure"]["entities"].type_ is TAG_Compound
    # Verify pynbt also reads entities from the real MC-generated .mcstructure sample
    assert len(expected["structure"]["entities"]) == 1
    assert expected["structure"]["entities"][0]["identifier"].value == "minecraft:pig"
    for idx in range(18):
        ab = block_at(actual, idx)
        if ab is not None:
            eb = block_at(expected, idx)
            assert eb is not None
            assert ab["name"].value == eb["name"].value
