#include "Data/MinecraftBlocks.h"

#include <fstream>
#include <memory>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include "Data/SchemaJson.h"

namespace {

std::unique_ptr<MinecraftBlocksData> g_blocksData;
std::uint64_t g_generation = 0;

nlohmann::json readJsonFile(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open JSON file: " + path.string());
    }
    return nlohmann::json::parse(file);
}

}  // namespace

std::filesystem::path getDefaultDataDir() {
#ifdef VANILLA_MAPPINGS_DATA_DIR
    return std::filesystem::path(VANILLA_MAPPINGS_DATA_DIR);
#elif defined(VANILLA_MAPPINGS_DIR)
    return std::filesystem::path(VANILLA_MAPPINGS_DIR) / "data";
#else
    return std::filesystem::current_path() / "data";
#endif
}

MinecraftBlocksData loadMinecraftBlocks(const std::filesystem::path& dataDir) {
    MinecraftBlocksData data;
    data.javaBlocks = readJsonFile(dataDir / "java-blocks.json").get<std::map<std::string, JavaBlock>>();
    data.bedrockBlocks = readJsonFile(dataDir / "bedrock-blocks.json").get<MojangBlocks>();
    return data;
}

void initMinecraftBlocks(const std::filesystem::path& dataDir) {
    g_blocksData = std::make_unique<MinecraftBlocksData>(loadMinecraftBlocks(dataDir));
    ++g_generation;
}

const MinecraftBlocksData& getMinecraftBlocks() {
    if (!g_blocksData) {
        initMinecraftBlocks();
    }
    return *g_blocksData;
}

std::uint64_t getMinecraftBlocksGeneration() {
    return g_generation;
}
