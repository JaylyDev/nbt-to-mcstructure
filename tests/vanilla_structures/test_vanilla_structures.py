import runpy
import zipfile
from pathlib import Path

from pynbt import NBTFile, TAG_Int_Array
from structure_v2 import decompress_structure

ROOT = Path(__file__).parents[2]


def test_vanilla_structures(cli_dir: Path):
    with zipfile.ZipFile(cli_dir / "vanilla_structures.zip") as archive:
        archive.extractall(cli_dir / "structures")
    nbt_files = list((cli_dir / "structures").rglob("*.nbt"))

    convert = runpy.run_path(str(ROOT / "cli" / "__main__.py"))["convert"]
    for nbt_file in nbt_files:
        convert(str(nbt_file), {})

    for nbt_file in nbt_files:
        mcstructure_path = nbt_file.with_suffix(".mcstructure")
        assert mcstructure_path.is_file()
        with open(mcstructure_path, "rb") as handle:
            mcstruct = NBTFile(handle, little_endian=True)
        assert mcstruct["format_version"].value == 2
        assert mcstruct["compression"].value == 1
        decompress_structure(mcstruct)
        block_indices = mcstruct["structure"]["block_indices"]
        assert block_indices.type_ is TAG_Int_Array
        assert len(block_indices) in (1, 2)
