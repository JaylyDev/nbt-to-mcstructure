"""Tests for V1 and V2 .mcstructure formats, version encoding, and settings.json options."""
import gzip
import io
import json
import shutil
import subprocess
import sys
from pathlib import Path

import pytest
from java_structures import MC_VERSION, getVersion, javaToBedrock
from pynbt import NBTFile, TAG_Byte_Array, TAG_Compound, TAG_Int, TAG_Int_Array, TAG_List, TAG_String
from structure_v1 import build_structure as build_v1_structure
from structure_v2 import build_structure as build_v2_structure, decompress_structure

ROOT = Path(__file__).parents[2]
SAMPLE_NBT_DIR = ROOT / "tests" / "blocks_and_entities" / "structures"
EXPECTED_DIR = ROOT / "tests" / "blocks_and_entities" / "expected"


def roundtrip_nbt(nbt: NBTFile) -> NBTFile:
    buf = io.BytesIO()
    nbt.save(buf.write, True)
    buf.seek(0)
    return NBTFile(buf, little_endian=True)


def load_mcstructure(path: Path) -> NBTFile:
    with open(path, "rb") as handle:
        mcstruct = NBTFile(handle, little_endian=True)
    decompress_structure(mcstruct)
    return mcstruct


def load_java_nbt(path: Path) -> NBTFile:
    with gzip.open(path, "rb") as handle:
        return NBTFile(handle)


def test_get_version_valid():
    assert getVersion("1.21.70.03") == 0x01154603
    assert getVersion("1.26.40.08") == 0x011A2808
    assert getVersion("1.26.70.00") == 0x011A4600
    assert getVersion("1.26.70.26") == 0x011A461A


@pytest.mark.parametrize(
    "bad_version",
    ["", "1.26", "1.26.70", "1.2.3.4.5", "1.300.0.0", "-1.0.0.0", "1.a.0.0", 12670],
)
def test_get_version_invalid(bad_version):
    with pytest.raises(ValueError):
        getVersion(bad_version)


@pytest.mark.parametrize("bad_format", [0, 3, -1, True, False, "2", None])
def test_java_to_bedrock_rejects_invalid_format_version(bad_format):
    nbt = load_java_nbt(SAMPLE_NBT_DIR / "plain_blocks.nbt")
    with pytest.raises(ValueError):
        javaToBedrock(nbt, "plain_blocks", {}, format_version=bad_format)


def test_v1_builder_uses_two_int_lists():
    size = [TAG_Int(2), TAG_Int(1), TAG_Int(1)]
    nbt, est = build_v1_structure(size, [0, -1], [-1, -1], [], {}, [])
    loaded = roundtrip_nbt(nbt)

    assert est == 16
    assert loaded["format_version"].value == 1
    bi = loaded["structure"]["block_indices"]
    assert bi.type_ is TAG_List
    assert len(bi) == 2
    assert [t.value for t in bi[0]] == [0, -1]
    assert [t.value for t in bi[1]] == [-1, -1]


def test_v2_builder_omits_empty_extra_layer():
    size = [TAG_Int(2), TAG_Int(1), TAG_Int(1)]
    nbt, est = build_v2_structure(size, [0, -1], None, [], {}, [], compression=False)
    loaded = roundtrip_nbt(nbt)

    assert est == 8
    assert loaded["format_version"].value == 2
    bi = loaded["structure"]["block_indices"]
    assert bi.type_ is TAG_Int_Array
    assert len(bi) == 1
    assert list(bi[0].value) == [0, -1]


def test_v2_builder_keeps_extra_layer_when_present():
    size = [TAG_Int(2), TAG_Int(1), TAG_Int(1)]
    nbt, est = build_v2_structure(size, [0, 0], [1, -1], [], {}, [], compression=False)
    loaded = roundtrip_nbt(nbt)

    assert est == 16
    assert loaded["format_version"].value == 2
    bi = loaded["structure"]["block_indices"]
    assert bi.type_ is TAG_Int_Array
    assert len(bi) == 2
    assert list(bi[0].value) == [0, 0]
    assert list(bi[1].value) == [1, -1]


def test_v2_is_significantly_smaller_than_v1_without_waterlogging():
    nbt = NBTFile(
        value={
            "size": TAG_List(TAG_Int, [TAG_Int(16), TAG_Int(16), TAG_Int(16)]),
            "palette": TAG_List(TAG_Compound, [TAG_Compound({"Name": TAG_String("minecraft:stone")})]),
            "blocks": TAG_List(
                TAG_Compound,
                [
                    TAG_Compound(
                        {
                            "pos": TAG_List(TAG_Int, [TAG_Int(x), TAG_Int(y), TAG_Int(z)]),
                            "state": TAG_Int(0),
                        }
                    )
                    for x in range(16)
                    for y in range(16)
                    for z in range(16)
                ],
            ),
            "entities": TAG_List(TAG_Compound, []),
        }
    )

    v1_nbt, _ = javaToBedrock(nbt, "cube", {}, format_version=1)
    v2_nbt, _ = javaToBedrock(nbt, "cube", {}, format_version=2)

    v1_buf, v2_buf = io.BytesIO(), io.BytesIO()
    v1_nbt.save(v1_buf.write, True)
    v2_nbt.save(v2_buf.write, True)

    assert len(v2_buf.getvalue()) < len(v1_buf.getvalue()) * 0.6


def test_cli_defaults_to_v2_and_matches_mc_26_70_layout(tmp_path: Path):
    struct_dir = tmp_path / "structures"
    struct_dir.mkdir()
    shutil.copy2(SAMPLE_NBT_DIR / "plain_blocks.nbt", struct_dir / "plain_blocks.nbt")
    shutil.copy2(SAMPLE_NBT_DIR / "stateful_waterlogged.nbt", struct_dir / "stateful_waterlogged.nbt")

    subprocess.run([sys.executable, ROOT / "cli" / "__main__.py"], cwd=tmp_path, check=True)

    assert not (struct_dir / "plain_blocks.nbt").exists()
    assert not (struct_dir / "stateful_waterlogged.nbt").exists()

    plain = load_mcstructure(struct_dir / "plain_blocks.mcstructure")
    mc_plain = load_mcstructure(EXPECTED_DIR / "v2" / "plain_blocks.mcstructure")
    assert plain["format_version"].value == mc_plain["format_version"].value == 2
    # The CLI compresses by default; the MC-generated fixtures are uncompressed.
    assert plain["compression"].value == 1
    assert mc_plain["compression"].value == 0
    assert plain["structure"]["block_indices"].type_ is mc_plain["structure"]["block_indices"].type_ is TAG_Int_Array
    assert len(plain["structure"]["block_indices"]) == len(mc_plain["structure"]["block_indices"]) == 1

    expected_ver = getVersion(MC_VERSION)
    for entry in plain["structure"]["palette"]["default"]["block_palette"]:
        assert entry["version"].value == expected_ver

    water = load_mcstructure(struct_dir / "stateful_waterlogged.mcstructure")
    mc_water = load_mcstructure(EXPECTED_DIR / "v2" / "stateful_waterlogged.mcstructure")
    assert water["format_version"].value == mc_water["format_version"].value == 2
    assert water["structure"]["block_indices"].type_ is mc_water["structure"]["block_indices"].type_ is TAG_Int_Array
    assert len(water["structure"]["block_indices"]) == len(mc_water["structure"]["block_indices"]) == 2


def test_cli_settings_override_v1_and_structure_version_and_block_mapping(tmp_path: Path):
    struct_dir = tmp_path / "structures"
    struct_dir.mkdir()
    shutil.copy2(SAMPLE_NBT_DIR / "plain_blocks.nbt", struct_dir / "custom_plain.nbt")
    settings = {
        "format_version": 1,
        "structure_version": "1.26.40.08",
        "delete_nbt_files": False,
        "block_mapping": [
            {
                "structure_id": "custom_*",
                "mapping": {"minecraft:stone": "minecraft:gold_block"},
            }
        ],
    }
    (tmp_path / "settings.json").write_text(json.dumps(settings), encoding="utf-8")

    subprocess.run([sys.executable, ROOT / "cli" / "__main__.py"], cwd=tmp_path, check=True)

    assert (struct_dir / "custom_plain.nbt").is_file()
    loaded = load_mcstructure(struct_dir / "custom_plain.mcstructure")
    mc_v1 = load_mcstructure(EXPECTED_DIR / "v1" / "plain_blocks.mcstructure")

    assert loaded["format_version"].value == mc_v1["format_version"].value == 1
    assert loaded["structure"]["block_indices"].type_ is mc_v1["structure"]["block_indices"].type_ is TAG_List
    assert len(loaded["structure"]["block_indices"]) == len(mc_v1["structure"]["block_indices"]) == 2

    palette = loaded["structure"]["palette"]["default"]["block_palette"]
    assert palette[0]["name"].value == "minecraft:gold_block"
    expected_ver = getVersion("1.26.40.08")
    for entry in palette:
        assert entry["version"].value == expected_ver


def test_v2_compression_roundtrip_preserves_structure():
    size = [TAG_Int(2), TAG_Int(2), TAG_Int(1)]
    block_indices = [0, 1, -1, -1]
    extra_block_indices = [1, -1, 0, -1]
    palette = [TAG_Compound({"name": TAG_String("minecraft:stone")})]
    entities = [TAG_Compound({"identifier": TAG_String("minecraft:pig")})]

    compressed, comp_est = build_v2_structure(size, block_indices, extra_block_indices, palette, {}, entities)
    plain, plain_est = build_v2_structure(size, block_indices, extra_block_indices, palette, {}, entities, compression=False)

    assert comp_est == len(compressed["structure"].value)
    assert plain_est == len(block_indices) * 4 * 2

    loaded_compressed = roundtrip_nbt(compressed)
    loaded_plain = roundtrip_nbt(plain)

    assert loaded_compressed["compression"].value == 1
    assert isinstance(loaded_compressed["structure"], TAG_Byte_Array)
    assert loaded_plain["compression"].value == 0
    assert type(loaded_plain["structure"]) is TAG_Compound

    decompress_structure(loaded_compressed)
    assert type(loaded_compressed["structure"]) is TAG_Compound
    structure = loaded_compressed["structure"]
    assert [list(layer.value) for layer in structure["block_indices"]] == [block_indices, extra_block_indices]
    assert structure["palette"]["default"]["block_palette"][0]["name"].value == "minecraft:stone"
    assert structure["entities"][0]["identifier"].value == "minecraft:pig"


def test_v2_compressed_output_is_smaller_than_uncompressed():
    nbt = NBTFile(
        value={
            "size": TAG_List(TAG_Int, [TAG_Int(16), TAG_Int(16), TAG_Int(16)]),
            "palette": TAG_List(TAG_Compound, [TAG_Compound({"Name": TAG_String("minecraft:stone")})]),
            "blocks": TAG_List(
                TAG_Compound,
                [
                    TAG_Compound(
                        {
                            "pos": TAG_List(TAG_Int, [TAG_Int(x), TAG_Int(y), TAG_Int(z)]),
                            "state": TAG_Int(0),
                        }
                    )
                    for x in range(16)
                    for y in range(16)
                    for z in range(16)
                ],
            ),
            "entities": TAG_List(TAG_Compound, []),
        }
    )

    compressed_nbt, _ = javaToBedrock(nbt, "cube", {}, format_version=2)
    plain_nbt, _ = javaToBedrock(nbt, "cube", {}, format_version=2, compression=False)

    compressed_buf, plain_buf = io.BytesIO(), io.BytesIO()
    compressed_nbt.save(compressed_buf.write, True)
    plain_nbt.save(plain_buf.write, True)

    assert len(compressed_buf.getvalue()) < len(plain_buf.getvalue())


def test_v1_output_has_no_compression_tag():
    nbt = NBTFile(
        value={
            "size": TAG_List(TAG_Int, [TAG_Int(1), TAG_Int(1), TAG_Int(1)]),
            "palette": TAG_List(TAG_Compound, [TAG_Compound({"Name": TAG_String("minecraft:stone")})]),
            "blocks": TAG_List(TAG_Compound, []),
            "entities": TAG_List(TAG_Compound, []),
        }
    )
    v1_nbt, _ = javaToBedrock(nbt, "tiny", {}, format_version=1)

    assert "compression" not in v1_nbt
    assert isinstance(v1_nbt["structure"], TAG_Compound)


def test_decompress_structure_leaves_uncompressed_roots_unchanged():
    # MC-generated v2 fixtures carry compression: 0 with a plain structure compound.
    with open(EXPECTED_DIR / "v2" / "plain_blocks.mcstructure", "rb") as handle:
        fixture = NBTFile(handle, little_endian=True)
    original = fixture["structure"]
    decompress_structure(fixture)
    assert fixture["compression"].value == 0
    assert fixture["structure"] is original

    # Roots without a compression tag at all also load as uncompressed.
    legacy = NBTFile(value={"format_version": TAG_Int(2), "structure": TAG_Compound({"x": TAG_Int(1)})})
    decompress_structure(legacy)
    assert type(legacy["structure"]) is TAG_Compound
    assert legacy["structure"]["x"].value == 1


def test_cli_compression_false_writes_uncompressed_structure(tmp_path: Path):
    struct_dir = tmp_path / "structures"
    struct_dir.mkdir()
    shutil.copy2(SAMPLE_NBT_DIR / "plain_blocks.nbt", struct_dir / "plain_blocks.nbt")
    settings = {"compression": False}
    (tmp_path / "settings.json").write_text(json.dumps(settings), encoding="utf-8")

    subprocess.run([sys.executable, ROOT / "cli" / "__main__.py"], cwd=tmp_path, check=True)

    with open(struct_dir / "plain_blocks.mcstructure", "rb") as handle:
        loaded = NBTFile(handle, little_endian=True)
    assert loaded["compression"].value == 0
    assert type(loaded["structure"]) is TAG_Compound
    assert isinstance(loaded["structure"]["block_indices"], TAG_List)
