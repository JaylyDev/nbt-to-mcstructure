<p align="center">
  <a href="./README.md">English</a> |
  <a href="./README_zh.md">简体中文</a>
</p>

# nbt-to-mcstructure

Converts Java .nbt files to Bedrock .mcstructure files

![demo_video](./assets/demo_video.gif)

## Introduction

This program is a port of [Structure Editor](https://mcbe-essentials.github.io/structure-editor/) originally made by [MCBE Essentials](https://mcbe-essentials.github.io/) in Python 3.

The reason this program is built in Python is because:

- JavaScript has a limit on the size of what `Buffer` and array can allocate in the engine unlike Python.
- Structure templates generated in their [structure editor](https://mcbe-essentials.github.io/structure-editor/) does not work in Minecraft, because Minecraft requires the `"block_indices"` field's arrays need to both be the same size.

This program also uses a custom converter built in C++ at [vanilla-mappings](./vanilla-mappings) so it can support converting the vanilla blocks on the latest version of Minecraft.

## Installation

### Binaries

Using the pre-built binaries is the recommended way to run `nbt-to-mcstructure` without needing to install Python or manage dependencies.

1. Download the latest release archive for your platform from the [GitHub Releases](https://github.com/JaylyDev/nbt-to-mcstructure/releases) page.
2. Extract the archive to a folder of your choice. It contains the `nbt-to-mcstructure` executable, a `resources` folder, and a `structures` folder.

### From source

Requires Python 3.11 or higher.

1. Clone this repository:
   ```bash
   git clone https://github.com/JaylyDev/nbt-to-mcstructure.git
   cd nbt-to-mcstructure
   ```
2. Install the required dependencies:
   ```bash
   pip install .
   ```

### Regolith filter

This converter is also available as a [Regolith](https://github.com/Bedrock-OSS/regolith) filter, allowing you to place `.nbt` structure files straight into `packs/BP/structures` so they are compiled into `.mcstructure` format automatically.

1. Add the following to your Regolith `filterDefinitions` in `config.json`:
   ```jsonc
   "nbt-to-mcstructure": {"url": "github.com/JaylyDev/nbt-to-mcstructure", "version": "HEAD"}
   ```
2. Add `"nbt-to-mcstructure"` to your profile's `filters` list in `config.json`.
3. Install the filter with `regolith install-all` (or `regolith install nbt-to-mcstructure`).

## Usage

### Running the Converter

**Using the Binaries (Recommended)**

1. Put your Java `.nbt` files in the `structures` folder next to the `nbt-to-mcstructure` executable (subfolders are supported).
2. Run the `nbt-to-mcstructure` executable, or invoke it from a terminal:
   ```bash
   ./nbt-to-mcstructure
   ```
3. All `.nbt` files in the `structures` folder will be converted to `.mcstructure` files in the same location.

**From Source**

1. Put your Java `.nbt` files in the `structures` folder at the repository root.
2. Run the converter from the repository root:
   ```bash
   python cli/__main__.py
   ```
3. All `.nbt` files in `structures` will be converted to `.mcstructure` files in place.

**Regolith Filter**

1. Put your Java `.nbt` files in `packs/BP/structures`.
2. Run `regolith run`. The filter converts all `.nbt` structure files into `.mcstructure` format and removes the original `.nbt` files from the compiled output by default to keep your project clean.

### CLI Arguments

Scalar options from `settings.json` can also be passed as command-line flags when running the binary or from source. CLI arguments override any matching values in `settings.json`, while `block_mapping` remains configured in `settings.json`.

| Flag | Values | Default | Description |
| --- | --- | --- | --- |
| `--format-version` | `1`, `2` | `2` | Output `.mcstructure` format version. |
| `--structure-version` | `major.minor.patch.revision` | `1.26.70.26` | Target Minecraft Bedrock version. |
| `--compression` | `true`, `false` | `true` | Compress format version `2` structure data with zlib. |
| `--custom-blocks` | `true`, `false` | `false` | Preserve custom blocks with their properties and NBT data. |
| `--delete-nbt-files` | `true`, `false` | `true` | Delete source `.nbt` files after conversion. |

Examples:

```bash
# Using the binary (Recommended)
./nbt-to-mcstructure --format-version 1 --structure-version 1.26.40.08 --delete-nbt-files false

# From source
python cli/__main__.py --format-version 1 --structure-version 1.26.40.08 --delete-nbt-files false
```

### Configuration (`settings.json`)

You can configure conversion options and custom block mappings using a `settings.json` file. Where `settings.json` is located depends on how you run the converter:

- **Binaries**: Create `settings.json` in the same folder as the `nbt-to-mcstructure` executable.
- **From source**: Create `settings.json` in your working directory (the repository root when running `python cli/__main__.py`).
- **Regolith filter**: Once installed, the filter generates `settings.json` at `data/nbt-to-mcstructure/settings.json` (inside your Regolith project's `dataPath`, e.g. `packs/data/nbt-to-mcstructure/settings.json`).

#### Block Mapping

Customize block mapping using vanilla overwrites or a custom namespace:

```jsonc
{
  "block_mapping": [
    {
      "structure_id": "add_your_structure_id_here", // Matches your file name (excluding the file suffix).
      "mapping": {
        "minecraft:dirt": "namespace:custom_dirt",
        "minecraft:stone": "namespace:custom_stone",
      },
    },
    {
      "structure_id": "add_another_structure_id_here",
      "mapping": {
        "minecraft:diamond_block": "namespace:custom_diamond_block",
        "minecraft:iron_ore": "namespace:custom_iron_ore",
      },
    },
  ],
}
```

##### Using Wildcards

Block mapping supports wildcards to simplify configurations. For example, instead of specifying mappings for each structure individually:

```jsonc
{
  "block_mapping": [
    {
      "structure_id": "oak_extra_small_1",
      "mapping": { "minecraft:oak_log": "namespace:custom_oak_log" },
    },
    {
      "structure_id": "oak_extra_small_2",
      "mapping": { "minecraft:oak_log": "namespace:custom_oak_log" },
    },
    {
      "structure_id": "oak_extra_small_3",
      "mapping": { "minecraft:oak_log": "namespace:custom_oak_log" },
    },
    {
      "structure_id": "oak_extra_small_4",
      "mapping": { "minecraft:oak_log": "namespace:custom_oak_log" },
    },
    {
      "structure_id": "oak_extra_small_5",
      "mapping": { "minecraft:oak_log": "namespace:custom_oak_log" },
    },
  ],
}
```

You can use a wildcard to reduce redundancy:

```jsonc
{
  "block_mapping": [
    {
      "structure_id": "oak_extra_small_*",
      "mapping": {
        "minecraft:oak_log": "namespace:custom_oak_log",
      },
    },
  ],
}
```

This approach saves space and simplifies configurations for large projects involving multiple similar structures, such as trees, houses, or castles.

#### Keeping `.nbt` Files

By default, `.nbt` files are deleted after they are converted. Set `delete_nbt_files` to `false` to keep them:

```jsonc
{
  "delete_nbt_files": false,
}
```

#### Structure Format Version and Minecraft Version

By default, structures are written in `.mcstructure` format version `2` (Minecraft Bedrock 26.50+) with `structure_version` set to `"1.26.70.26"` (`major.minor.patch.revision`). To target older Bedrock versions (such as 26.40 or earlier), set `format_version` to `1` and optionally override `structure_version`:

```jsonc
{
  "format_version": 1,
  "structure_version": "1.26.40.08",
}
```

#### Structure Compression

`.mcstructure` format version `2` files store the structure data zlib-compressed by default to reduce file size. This only applies to format version `2`; version `1` is always written uncompressed. Set `compression` to `false` to disable compression:

```jsonc
{
  "compression": false,
}
```

#### Custom Blocks

By default, unmapped custom blocks are omitted (written as `-1` in `block_indices`). Set `custom_blocks` to `true` to preserve custom blocks (any block whose identifier uses a namespace other than `minecraft:`) along with their block properties and block entity NBT data:

```jsonc
{
  "custom_blocks": true,
}
```

## Contributing

We welcome contributions to keep this converter up-to-date and efficient.

- Create [GitHub Issues](https://github.com/JaylyDev/nbt-to-mcstructure/issues) for any bug reports, feature requests, install issues, RFCs, thoughts, etc.

For specific inquiries, please reach out to the relevant maintainer on Discord:

- **JaylyDev** (Discord: `jaylymc`): For inquiries regarding the core program.
- **ThijsHankelMC** (Discord: `thijsmc`): For inquiries regarding the Regolith filter.
