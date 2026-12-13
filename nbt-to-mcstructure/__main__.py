import argparse
from rich.progress import Progress, TextColumn, BarColumn, DownloadColumn, TransferSpeedColumn, TimeRemainingColumn
import pathlib
import gzip
import pynbt
from time import time
from java_structures import DEFAULT_FORMAT_VERSION, MC_VERSION, getVersion, javaToBedrock, config
from os import listdir, makedirs, remove
from os.path import isfile, join, isdir
import threading
import json
import re
import warnings
from typing import Literal, NotRequired, TypedDict

structurePath = config['structures_path']
settings_path = config['settings_path']

class BlockMappingEntry(TypedDict):
    """Block replacements for structures whose ID matches structure_id, which may contain * wildcards."""
    structure_id: str
    mapping: dict[str, str]

class Settings(TypedDict):
    """Contents of settings.json."""
    block_mapping: NotRequired[list[BlockMappingEntry]]
    compression: NotRequired[bool]
    custom_blocks: NotRequired[bool]
    delete_nbt_files: NotRequired[bool]
    format_version: NotRequired[Literal[1, 2]]
    structure_version: NotRequired[str]

def get_block_mapping(structure_id: str, settings: Settings) -> dict[str, str]:
    for entry in settings.get("block_mapping", []):
        pattern = entry["structure_id"]
        if "*" in pattern:
            regex = re.compile("^" + re.escape(pattern).replace("\\*", ".*") + "$")
            if regex.match(structure_id):
                return entry["mapping"]
        elif pattern == structure_id:
            return entry["mapping"]
    return {}

def get_structure_id(file_path: str) -> str:
    return pathlib.Path(file_path).stem

def convert(file: str, settings: Settings):
    mcstructureFile = file.replace(pathlib.Path(file).suffix, '') + '.mcstructure'
    structure_id = get_structure_id(file)
    print(f"Converting '{file}' to '{mcstructureFile}' with structure ID '{structure_id}'")

    print("Reading " + file)
    io = gzip.open(file, mode="rb+")

    print("Parsing " + file)
    startTime = time()
    nbt = pynbt.NBTFile(io)
    print(f"Loaded {file} in {round((time() - startTime) * 1000, 2)} ms")

    # Get custom mapping
    block_mapping = get_block_mapping(structure_id, settings)
    format_version = settings.get("format_version", DEFAULT_FORMAT_VERSION)
    structure_version = settings.get("structure_version", MC_VERSION)
    compression = settings.get("compression", True)
    custom_blocks = settings.get("custom_blocks", False)

    mcstructure, size = javaToBedrock(
        nbt, structure_id, block_mapping, format_version, structure_version, compression, custom_blocks
    )
    startTime = time()

    with open(mcstructureFile, 'wb') as io:
        columns = (
            TextColumn("[progress.description]{task.description}"),
            BarColumn(),
            DownloadColumn(),
            TransferSpeedColumn(),
            TextColumn("eta"),
            TimeRemainingColumn(),
        )
        with Progress(*columns, refresh_per_second=30) as progress:
            task = progress.add_task("[cyan]Writing mcstructure...", total=size)
            global completed
            global timer
            completed = 0

            def write(data: bytes):
                global completed
                io.write(data)
                completed += len(data)

            def renderWriteProgress():
                global timer
                progress.update(task, completed=completed)
                timer = threading.Timer(1 / 30, renderWriteProgress)
                timer.start()

            renderWriteProgress()
            mcstructure.save(write, True)

            # stop progress as mcstructure file has been saved
            timer.cancel()
            progress.update(task, completed=completed, total=completed)
            progress.stop()

            print(f"Wrote {mcstructureFile} in {round((time() - startTime) * 1000, 2)} ms\n")

def get_nbtFiles(dirpath: str) -> list[str]:
    files = []
    for f in listdir(dirpath):
        path = join(dirpath, f)
        if isfile(path) and f.endswith(".nbt"):
            files.append(path)
        elif isdir(path):
            for file in get_nbtFiles(path):
                files.append(file)
    return files

## -----------
## MAIN
## -----------
def parse_bool(value: str) -> bool:
    lowered = value.lower()
    if lowered == "true":
        return True
    if lowered == "false":
        return False
    raise argparse.ArgumentTypeError("expected 'true' or 'false'")

def parse_structure_version(value: str) -> str:
    try:
        getVersion(value)
    except ValueError as exc:
        raise argparse.ArgumentTypeError(str(exc)) from exc
    return value

def parse_args(argv: list[str] | None = None) -> Settings:
    parser = argparse.ArgumentParser(
        prog="nbt-to-mcstructure",
        description="Convert Java .nbt files to Bedrock .mcstructure files.",
    )
    parser.add_argument(
        "--compression",
        type=parse_bool,
        default=None,
        metavar="{true,false}",
        help="Compress v2 .mcstructure files with zlib (default: true).",
    )
    parser.add_argument(
        "--custom-blocks",
        type=parse_bool,
        default=None,
        metavar="{true,false}",
        help="Preserve custom blocks with their properties and NBT data (default: false).",
    )
    parser.add_argument(
        "--delete-nbt-files",
        type=parse_bool,
        default=None,
        metavar="{true,false}",
        help="Delete source .nbt files after conversion (default: true).",
    )
    parser.add_argument(
        "--format-version",
        type=int,
        choices=(1, 2),
        default=None,
        help=f"Output .mcstructure format version (default: {DEFAULT_FORMAT_VERSION}).",
    )
    parser.add_argument(
        "--structure-version",
        type=parse_structure_version,
        default=None,
        help=f"Target Minecraft version as major.minor.patch.revision (default: {MC_VERSION}).",
    )
    args = parser.parse_args(argv)
    overrides: Settings = {}
    if args.compression is not None:
        overrides["compression"] = args.compression
    if args.custom_blocks is not None:
        overrides["custom_blocks"] = args.custom_blocks
    if args.delete_nbt_files is not None:
        overrides["delete_nbt_files"] = args.delete_nbt_files
    if args.format_version is not None:
        overrides["format_version"] = args.format_version
    if args.structure_version is not None:
        overrides["structure_version"] = args.structure_version
    return overrides

def main():
    warnings.formatwarning = lambda msg, cat, *_: f"{cat.__name__}: {msg}\n"
    cli_settings = parse_args()

    # Load settings file
    settings: Settings = {}
    if isfile(settings_path):
        f = open(settings_path, "r")
        json_file = f.read()
        settings = json.loads(json_file)
    settings.update(cli_settings)
    
    # Convert structures
    makedirs(structurePath, exist_ok=True)
    nbtFiles = get_nbtFiles(structurePath)
    if len(nbtFiles) == 0:
        print(f"There are 0 .nbt files in '{structurePath}' folder.")
    else:
        for file in nbtFiles:
            convert(file, settings)

        # Delete .nbt files after processing
        if settings.get("delete_nbt_files", True):
            for file in nbtFiles:
                try:
                    remove(file)
                except Exception as e:
                    print(f"Error deleting file {file}: {e}")

if __name__ == "__main__":
    main()