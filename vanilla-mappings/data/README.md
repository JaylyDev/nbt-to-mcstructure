# Vanilla Mappings Data Files

Block metadata and generated C++ headers are fetched automatically during CMake configuration using the pinned versions in [`cli/data/versions.json`](../../cli/data/versions.json) (mirrored in [`nbt-to-mcstructure/versions.json`](../../nbt-to-mcstructure/versions.json)).

Sources:

- `bedrock-blocks.json`: https://github.com/Mojang/bedrock-samples/
- `java-blocks.json`: https://github.com/HiveGamesOSS/Chunker/tree/main/cli/data/java/

## Checking and Updating Pinned Versions

Check whether newer compatible upstream versions (latest Bedrock preview and latest Java snapshot where Java <= Bedrock) are available:

```bash
python vanilla-mappings/scripts/generate_vanilla_data.py --check
```

Update `cli/data/versions.json` and `nbt-to-mcstructure/versions.json` to the latest compatible upstream versions (preserving unrelated keys such as `blockstates`):

```bash
python vanilla-mappings/scripts/generate_vanilla_data.py --update --no-generate
```

Omit `--no-generate` (and optionally pass `--data-dir` and `--generated-dir`) to also fetch metadata and regenerate C++ headers immediately.
