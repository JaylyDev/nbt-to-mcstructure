"""Tests for CLI arguments and their precedence over settings.json."""
import json
import shutil
import subprocess
import sys
from pathlib import Path

import pytest
from java_structures import getVersion
from pynbt import NBTFile, TAG_Byte_Array, TAG_Compound, TAG_List
from structure_v2 import decompress_structure

ROOT = Path(__file__).parents[2]
CLI_MAIN = ROOT / "cli" / "__main__.py"
SAMPLE_NBT = ROOT / "tests" / "blocks_and_entities" / "structures" / "plain_blocks.nbt"


def prepare_structure(work_dir: Path, name: str = "plain_blocks.nbt") -> Path:
    struct_dir = work_dir / "structures"
    struct_dir.mkdir(exist_ok=True)
    target = struct_dir / name
    shutil.copy2(SAMPLE_NBT, target)
    return target


def read_raw_mcstructure(path: Path) -> NBTFile:
    with open(path, "rb") as handle:
        return NBTFile(handle, little_endian=True)


def test_cli_args_without_settings_v1_keep_nbt(tmp_path: Path):
    nbt_path = prepare_structure(tmp_path)

    subprocess.run(
        [
            sys.executable,
            CLI_MAIN,
            "--format-version",
            "1",
            "--structure-version",
            "1.26.40.08",
            "--delete-nbt-files",
            "false",
        ],
        cwd=tmp_path,
        check=True,
    )

    assert nbt_path.is_file()
    loaded = read_raw_mcstructure(nbt_path.with_suffix(".mcstructure"))
    assert loaded["format_version"].value == 1
    assert "compression" not in loaded
    assert loaded["structure"]["block_indices"].type_ is TAG_List

    expected_ver = getVersion("1.26.40.08")
    for entry in loaded["structure"]["palette"]["default"]["block_palette"]:
        assert entry["version"].value == expected_ver


def test_cli_args_without_settings_compression_false_deletes_nbt(tmp_path: Path):
    nbt_path = prepare_structure(tmp_path)

    subprocess.run(
        [
            sys.executable,
            CLI_MAIN,
            "--compression",
            "false",
            "--delete-nbt-files",
            "true",
        ],
        cwd=tmp_path,
        check=True,
    )

    assert not nbt_path.exists()
    loaded = read_raw_mcstructure(nbt_path.with_suffix(".mcstructure"))
    assert loaded["format_version"].value == 2
    assert loaded["compression"].value == 0
    assert type(loaded["structure"]) is TAG_Compound


def test_cli_args_bool_case_insensitive(tmp_path: Path):
    nbt_path = prepare_structure(tmp_path)

    subprocess.run(
        [
            sys.executable,
            CLI_MAIN,
            "--compression",
            "TRUE",
            "--delete-nbt-files",
            "FALSE",
        ],
        cwd=tmp_path,
        check=True,
    )

    assert nbt_path.is_file()
    loaded = read_raw_mcstructure(nbt_path.with_suffix(".mcstructure"))
    assert loaded["format_version"].value == 2
    assert loaded["compression"].value == 1
    assert isinstance(loaded["structure"], TAG_Byte_Array)


def test_cli_args_override_settings_json_and_preserve_unoverridden(tmp_path: Path):
    nbt_path = prepare_structure(tmp_path, "custom_plain.nbt")
    settings = {
        "format_version": 1,
        "structure_version": "1.26.40.08",
        "compression": False,
        "delete_nbt_files": False,
        "block_mapping": [
            {
                "structure_id": "custom_*",
                "mapping": {"minecraft:stone": "minecraft:gold_block"},
            }
        ],
    }
    (tmp_path / "settings.json").write_text(json.dumps(settings), encoding="utf-8")

    subprocess.run(
        [
            sys.executable,
            CLI_MAIN,
            "--format-version",
            "2",
            "--compression",
            "true",
            "--delete-nbt-files",
            "true",
        ],
        cwd=tmp_path,
        check=True,
    )

    assert not nbt_path.exists()
    loaded = read_raw_mcstructure(nbt_path.with_suffix(".mcstructure"))
    assert loaded["format_version"].value == 2
    assert loaded["compression"].value == 1
    assert isinstance(loaded["structure"], TAG_Byte_Array)

    decompress_structure(loaded)
    palette = loaded["structure"]["palette"]["default"]["block_palette"]
    assert palette[0]["name"].value == "minecraft:gold_block"
    expected_ver = getVersion("1.26.40.08")
    for entry in palette:
        assert entry["version"].value == expected_ver


def test_cli_args_reverse_override_v1_and_keep_nbt(tmp_path: Path):
    nbt_path = prepare_structure(tmp_path)
    settings = {
        "format_version": 2,
        "compression": True,
        "delete_nbt_files": True,
    }
    (tmp_path / "settings.json").write_text(json.dumps(settings), encoding="utf-8")

    subprocess.run(
        [
            sys.executable,
            CLI_MAIN,
            "--format-version",
            "1",
            "--structure-version",
            "1.26.40.08",
            "--delete-nbt-files",
            "false",
        ],
        cwd=tmp_path,
        check=True,
    )

    assert nbt_path.is_file()
    loaded = read_raw_mcstructure(nbt_path.with_suffix(".mcstructure"))
    assert loaded["format_version"].value == 1
    assert "compression" not in loaded
    expected_ver = getVersion("1.26.40.08")
    for entry in loaded["structure"]["palette"]["default"]["block_palette"]:
        assert entry["version"].value == expected_ver


def test_cli_args_reverse_override_compression_false(tmp_path: Path):
    nbt_path = prepare_structure(tmp_path)
    settings = {
        "format_version": 2,
        "compression": True,
        "delete_nbt_files": True,
    }
    (tmp_path / "settings.json").write_text(json.dumps(settings), encoding="utf-8")

    subprocess.run(
        [
            sys.executable,
            CLI_MAIN,
            "--compression",
            "false",
        ],
        cwd=tmp_path,
        check=True,
    )

    assert not nbt_path.exists()
    loaded = read_raw_mcstructure(nbt_path.with_suffix(".mcstructure"))
    assert loaded["format_version"].value == 2
    assert loaded["compression"].value == 0
    assert type(loaded["structure"]) is TAG_Compound


def test_cli_help_exits_cleanly_without_creating_structures(tmp_path: Path):
    result = subprocess.run(
        [sys.executable, CLI_MAIN, "--help"],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
    )

    assert result.returncode == 0
    for flag in ("--compression", "--delete-nbt-files", "--format-version", "--structure-version"):
        assert flag in result.stdout
    assert not (tmp_path / "structures").exists()


@pytest.mark.parametrize(
    "bad_args",
    [
        ["--format-version", "3"],
        ["--format-version", "abc"],
        ["--compression", "maybe"],
        ["--delete-nbt-files", "1"],
        ["--structure-version", "1.26"],
        ["--structure-version", "1.300.0.0"],
        ["--unknown-flag"],
    ],
)
def test_cli_invalid_args_exit_with_error(tmp_path: Path, bad_args: list[str]):
    result = subprocess.run(
        [sys.executable, CLI_MAIN, *bad_args],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
    )

    assert result.returncode == 2
    assert not (tmp_path / "structures").exists()
