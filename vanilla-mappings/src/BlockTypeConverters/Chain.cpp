#include "BlockTypeConverters/Chain.h"

#include "Data/VanillaData.h"

namespace {
using BedrockChainProperties = IronChainStates;
}

JavaChainProperties JavaChainProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "axis", "y"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock ChainTypeConverter::convertTyped(const std::string& id, const JavaChainProperties& properties) const {
    BedrockChainProperties state;
    state.pillar_axis = properties.axis.empty() ? "y" : properties.axis;
    // Bedrock 1.26.70.3 replaced minecraft:chain with minecraft:iron_chain
    const std::string targetId = (id == "minecraft:chain") ? "minecraft:iron_chain" : id;
    return toBedrockBlock(targetId, state);
}

BedrockBlock ChainTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaChainProperties::fromMap(properties));
}
