#include "BlockTypeConverters/RedstoneOre.h"

#include "Data/VanillaData.h"

namespace {
using BedrockRedstoneOreProperties = EmptyStates;
}

JavaRedstoneOreProperties JavaRedstoneOreProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "lit", "false"),
    };
}

BedrockBlock RedstoneOreTypeConverter::convertTyped(const std::string& id, const JavaRedstoneOreProperties& properties) const {
    BedrockRedstoneOreProperties state{};
    if (properties.lit == "true") {
        if (id == "minecraft:redstone_ore") {
            return toBedrockBlock("minecraft:lit_redstone_ore", state);
        }
        if (id == "minecraft:deepslate_redstone_ore") {
            return toBedrockBlock("minecraft:lit_deepslate_redstone_ore", state);
        }
    }
    return toBedrockBlock(id, state);
}

BedrockBlock RedstoneOreTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRedstoneOreProperties::fromMap(properties));
}
