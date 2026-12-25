#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include "Data/Schema.h"

struct MinecraftBlocksData {
    std::map<std::string, JavaBlock> javaBlocks;
    MojangBlocks bedrockBlocks;
};

std::filesystem::path getDefaultDataDir();
MinecraftBlocksData loadMinecraftBlocks(const std::filesystem::path& dataDir = getDefaultDataDir());
void initMinecraftBlocks(const std::filesystem::path& dataDir = getDefaultDataDir());
const MinecraftBlocksData& getMinecraftBlocks();
std::uint64_t getMinecraftBlocksGeneration();
