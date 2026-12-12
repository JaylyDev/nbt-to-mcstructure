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

## 使用方法

1. 安装所需的依赖项：
   ```
   pip install -r requirements.txt
   ```
2. 切换到`cli`文件夹
3. 将你的 Java 版本的 `.nbt` 文件放入 `structures` 文件夹中。

4. 运行 `__main__.py`，程序会将 `structures` 文件夹中的所有 Java 结构文件转换为基岩结构格式，并在 `structures` 文件夹中生成转换后的文件。

### 命令行参数

`settings.json` 中的标量选项也可以通过命令行参数传入。命令行参数会覆盖 `settings.json` 中对应的配置，而 `block_mapping` 仍在 `settings.json` 中配置。

| 参数 | 可选值 | 默认值 | 说明 |
| --- | --- | --- | --- |
| `--format-version` | `1`、`2` | `2` | 输出的 `.mcstructure` 格式版本。 |
| `--structure-version` | `major.minor.patch.revision` | `1.26.70.26` | 目标 Minecraft 基岩版版本号。 |
| `--compression` | `true`、`false` | `true` | 使用 zlib 压缩格式版本 `2` 的结构数据。 |
| `--delete-nbt-files` | `true`、`false` | `true` | 转换完成后删除原始 `.nbt` 文件。 |

示例：

```
python __main__.py --format-version 1 --structure-version 1.26.40.08 --delete-nbt-files false
```

## 更新内容

- 优化了转换速度，对方块实体转换过程添加了进度条
- 更新了适配版本：1.21.70
- 修复了熔炉、高炉、烟熏炉的转换
- 修复了生物头颅的转换，并添加了头颅朝向
- 修复了杜鹃花从花盆命名问题
- 修复了活版门或门的方向错误问题
- 添加了旗帜的转换和旗帜图案的转换
- 修复了刷怪笼转换报错的问题。但还剩一些小bug：同时转换多个刷怪笼会导致刷怪笼内怪物种类可能不正确

## 未来更新

- 展示框的转换
- 刷怪笼的完全转换
- 其他实体方块的转换

## 再生层过滤器

这个转换器也可以作为 [Regolith](https://github.com/Bedrock-OSS/regolith) 的一个过滤器使用。
该过滤器允许你直接将 `.nbt` 结构文件放入 `packs/BP/structures` 文件夹中，它们将被编译为 `.mcstructure` 格式。

### 工作原理

过滤器：

- 将 `.nbt` 结构文件转换为 `.mcstructure` 格式。
- 删除编译版本中的原始 `.nbt` 文件，以保持项目整洁。

### 启用过滤器

将以下内容添加到你的 Regolith 过滤器定义中以启用过滤器：

```jsonc
"nbt-to-mcstructure": {"url": "github.com/JaylyDev/nbt-to-mcstructure", "version": "HEAD"}
```

### 配置

安装完成后，过滤器会在 `data/nbt-to-mcstructure/` 文件夹中生成一个 `settings.json` 文件。你可以通过这个文件自定义方块映射，既可以使用原版覆盖，也可以定义自定义命名空间。

#### 示例 `settings.json`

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

### 使用通配符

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

### 保留 `.nbt` 文件

默认情况下，`.nbt` 文件在转换后会被删除。将 `delete_nbt_files` 设置为 `false` 即可保留它们：

```jsonc
{
  "delete_nbt_files": false,
}
```

### 结构格式版本与 Minecraft 版本

默认情况下，结构文件会以 `.mcstructure` 格式版本 `2`（Minecraft 基岩版 26.50+）输出，并将 `structure_version` 设置为 `"1.26.70.26"`（`major.minor.patch.revision` 格式）。如需兼容旧版基岩版（如 26.40 及更早版本），可将 `format_version` 设为 `1`，并按需调整 `structure_version`：

```jsonc
{
  "format_version": 1,
  "structure_version": "1.26.40.08",
}
```

### 结构压缩

`.mcstructure` 格式版本 `2` 的文件默认使用 zlib 压缩存储结构数据，以减小文件体积。此选项仅适用于格式版本 `2`；版本 `1` 始终以未压缩方式写入。将 `compression` 设置为 `false` 即可禁用压缩：

```jsonc
{
  "compression": false,
}
```

## 贡献

我们欢迎贡献，以保持这个转换器的更新和高效。如有疑问或想合作，请联系：

- **JaylyDev**：关于核心程序的问题。
- **ThijsHankelMC**：关于 Regolith 过滤器的问题。
- **rukiroki**: 修复了bug，适配了新版本。

Discord 用户名：

- **jaylymc**
- **thijsmc**
