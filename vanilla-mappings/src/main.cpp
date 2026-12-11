#include <filesystem>
#include <iostream>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/JavaBlockTypes.hpp"
#include "Data/MinecraftBlocks.hpp"

int main(int argc, char* argv[]) {
    std::filesystem::path dataDir = argc > 1 ? std::filesystem::path(argv[1]) : getDefaultDataDir();
    initMinecraftBlocks(dataDir);
    const auto& data = getMinecraftBlocks();

    std::cout << "Loaded Java blocks: " << data.javaBlocks.size() << "\n";
    std::cout << "Loaded Bedrock data_items: " << data.bedrockBlocks.data_items.size() << "\n";
    std::cout << "Loaded Bedrock block_properties: " << data.bedrockBlocks.block_properties.size() << "\n";

    EmptyBlockTypeConverter emptyConverter;
    const auto stone = emptyConverter.convert("minecraft:stone", {});
    const auto bedrock = emptyConverter.convert("minecraft:bedrock", {});
    std::cout << "Sample empty conversion: " << stone.name << ", " << bedrock.name << "\n";

    const auto it = data.javaBlocks.find("minecraft:poplar_slab");
    if (it != data.javaBlocks.end()) {
        std::cout << "Sample resolved type (minecraft:poplar_slab): "
                  << resolveJavaBlockType(it->first, it->second) << "\n";
    }
    return 0;
}
