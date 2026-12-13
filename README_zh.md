<p align="center">
  <a href="./README.md">English</a> |
  <a href="./README_zh.md">简体中文</a>
</p>

# nbt-to-mcstructure

将 Java 版本的 `.nbt` 文件转换为基岩版的 `.mcstructure` 文件

![演示视频](./assets/demo_video.gif)

## 介绍

这个程序是 [Structure Editor](https://mcbe-essentials.github.io/structure-editor/) 的一个移植版本，原版由 [MCBE Essentials](https://mcbe-essentials.github.io/) 使用 Python 3 编写。

选择使用 Python 编写这个程序的原因是：

- JavaScript 在引擎中对 `Buffer` 和数组的分配大小有限制，而 Python 没有这种限制。
- 在他们的 [Structure Editor](https://mcbe-essentials.github.io/structure-editor/) 中生成的结构模板无法在 Minecraft 中使用，因为 Minecraft 要求 `"block_indices"` 字段的数组必须具有相同的大小。

本程序还在 [vanilla-mappings](./vanilla-mappings) 中使用了基于 C++ 构建的自定义转换器，从而支持转换最新版本 Minecraft 中的原版方块。

## 安装

### 预编译二进制文件

推荐使用预编译的二进制文件运行 `nbt-to-mcstructure`，无需安装 Python 或管理依赖项。

1. 从 [GitHub Releases](https://github.com/JaylyDev/nbt-to-mcstructure/releases) 页面下载适用于你平台的最新发行压缩包。
2. 将压缩包解压到任意文件夹。解压后会包含 `nbt-to-mcstructure` 可执行文件、`resources` 文件夹和 `structures` 文件夹。

### 从源码安装

需要 Python 3.11 或更高版本。

1. 克隆本仓库：
   ```bash
   git clone https://github.com/JaylyDev/nbt-to-mcstructure.git
   cd nbt-to-mcstructure
   ```
2. 安装所需依赖项：
   ```bash
   pip install .
   ```

### Regolith 过滤器

这个转换器也可以作为 [Regolith](https://github.com/Bedrock-OSS/regolith) 过滤器使用，允许你直接将 `.nbt` 结构文件放入 `packs/BP/structures` 文件夹中，在构建时自动编译为 `.mcstructure` 格式。

1. 将以下内容添加到 `config.json` 中的 Regolith `filterDefinitions`：
   ```jsonc
   "nbt-to-mcstructure": {"url": "github.com/JaylyDev/nbt-to-mcstructure", "version": "HEAD"}
   ```
2. 将 `"nbt-to-mcstructure"` 添加到 `config.json` 中对应配置方案的 `filters` 列表中。
3. 运行 `regolith install-all`（或 `regolith install nbt-to-mcstructure`）安装过滤器。

## 使用方法

### 运行转换器

**使用预编译二进制文件（推荐）**

1. 将你的 Java 版 `.nbt` 文件放入与 `nbt-to-mcstructure` 可执行文件同目录的 `structures` 文件夹中（支持嵌套子文件夹）。
2. 运行 `nbt-to-mcstructure` 可执行文件，或在终端中运行：
   ```bash
   ./nbt-to-mcstructure
   ```
3. `structures` 文件夹中的所有 `.nbt` 文件都会在原地转换为 `.mcstructure` 文件。

**从源码运行**

1. 将你的 Java 版 `.nbt` 文件放入仓库根目录下的 `structures` 文件夹中。
2. 在仓库根目录运行转换器：
   ```bash
   python cli/__main__.py
   ```
3. `structures` 文件夹中的所有 `.nbt` 文件都会在原地转换为 `.mcstructure` 文件。

**Regolith 过滤器**

1. 将你的 Java 版 `.nbt` 文件放入 `packs/BP/structures` 文件夹中。
2. 运行 `regolith run`。过滤器会将所有 `.nbt` 结构文件转换为 `.mcstructure` 格式，并默认删除编译输出中的原始 `.nbt` 文件以保持项目整洁。

### 命令行参数

使用二进制文件或从源码运行时，`settings.json` 中的标量选项也可以通过命令行参数传入。命令行参数会覆盖 `settings.json` 中对应的配置，而 `block_mapping` 仍在 `settings.json` 中配置。

| 参数 | 可选值 | 默认值 | 说明 |
| --- | --- | --- | --- |
| `--format-version` | `1`、`2` | `2` | 输出的 `.mcstructure` 格式版本。 |
| `--structure-version` | `major.minor.patch.revision` | `1.26.70.26` | 目标 Minecraft 基岩版版本号。 |
| `--compression` | `true`、`false` | `true` | 使用 zlib 压缩格式版本 `2` 的结构数据。 |
| `--custom-blocks` | `true`、`false` | `false` | 保留自定义方块及其属性和 NBT 数据。 |
| `--delete-nbt-files` | `true`、`false` | `true` | 转换完成后删除原始 `.nbt` 文件。 |

示例：

```bash
# 使用二进制文件（推荐）
./nbt-to-mcstructure --format-version 1 --structure-version 1.26.40.08 --delete-nbt-files false

# 从源码运行
python cli/__main__.py --format-version 1 --structure-version 1.26.40.08 --delete-nbt-files false
```

### 配置（`settings.json`）

你可以使用 `settings.json` 文件自定义转换选项和方块映射。`settings.json` 的存放位置取决于你的运行方式：

- **预编译二进制文件**：在与 `nbt-to-mcstructure` 可执行文件相同的文件夹中创建 `settings.json`。
- **从源码运行**：在工作目录（即运行 `python cli/__main__.py` 时的仓库根目录）中创建 `settings.json`。
- **Regolith 过滤器**：安装完成后，过滤器会在 `data/nbt-to-mcstructure/settings.json` 生成配置文件（位于 Regolith 项目的 `dataPath` 下，例如 `packs/data/nbt-to-mcstructure/settings.json`）。

#### 方块映射

通过原版覆盖或自定义命名空间来定制方块映射：

```jsonc
{
  "block_mapping": [
    {
      "structure_id": "在此处添加你的结构文件 ID", // 匹配你的文件名（不包括文件后缀）。
      "mapping": {
        "minecraft:dirt": "namespace:custom_dirt",
        "minecraft:stone": "namespace:custom_stone",
      },
    },
    {
      "structure_id": "在此处添加另一个结构文件 ID",
      "mapping": {
        "minecraft:diamond_block": "namespace:custom_diamond_block",
        "minecraft:iron_ore": "namespace:custom_iron_ore",
      },
    },
  ],
}
```

##### 使用通配符

方块映射支持通配符，以简化配置。例如，无需为每个结构单独指定映射：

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

你可以使用通配符来减少冗余：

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

这种方法可以节省空间，并简化涉及多个类似结构（如树木、房屋或城堡）的大型项目的配置。

#### 保留 `.nbt` 文件

默认情况下，`.nbt` 文件在转换后会被删除。将 `delete_nbt_files` 设置为 `false` 即可保留它们：

```jsonc
{
  "delete_nbt_files": false,
}
```

#### 结构格式版本与 Minecraft 版本

默认情况下，结构文件会以 `.mcstructure` 格式版本 `2`（Minecraft 基岩版 26.50+）输出，并将 `structure_version` 设置为 `"1.26.70.26"`（`major.minor.patch.revision` 格式）。如需兼容旧版基岩版（如 26.40 及更早版本），可将 `format_version` 设为 `1`，并按需调整 `structure_version`：

```jsonc
{
  "format_version": 1,
  "structure_version": "1.26.40.08",
}
```

#### 结构压缩

`.mcstructure` 格式版本 `2` 的文件默认使用 zlib 压缩存储结构数据，以减小文件体积。此选项仅适用于格式版本 `2`；版本 `1` 始终以未压缩方式写入。将 `compression` 设置为 `false` 即可禁用压缩：

```jsonc
{
  "compression": false,
}
```

#### 自定义方块

默认情况下，未映射的自定义方块会被省略（在 `block_indices` 中写入 `-1`）。将 `custom_blocks` 设置为 `true` 即可保留自定义方块（命名空间不是 `minecraft:` 的方块）及其方块属性和方块实体 NBT 数据：

```jsonc
{
  "custom_blocks": true,
}
```

## 贡献

我们欢迎贡献，以保持这个转换器的更新和高效。

- 如遇到任何 Bug 反馈、功能建议、安装问题、RFC 或其他想法，请创建 [GitHub Issues](https://github.com/JaylyDev/nbt-to-mcstructure/issues)。

如有特定领域的咨询，请在 Discord 上联系对应的维护者：

- **JaylyDev**（Discord：`jaylymc`）：关于核心程序的相关问题。
- **ThijsHankelMC**（Discord：`thijsmc`）：关于 Regolith 过滤器的相关问题。
