#include "BlockTypeConverters/AmethystCluster.h"

#include "Data/VanillaData.h"

namespace {
using BedrockAmethystClusterProperties = AmethystClusterStates;
}

JavaAmethystClusterProperties JavaAmethystClusterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "up"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock AmethystClusterTypeConverter::convertTyped(const std::string& id, const JavaAmethystClusterProperties& properties) const {
    BedrockAmethystClusterProperties states;
    states.minecraft_block_face = properties.facing.empty() ? "up" : properties.facing;
    return toBedrockBlock(id, states);
}

BedrockBlock AmethystClusterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaAmethystClusterProperties::fromMap(properties));
}
