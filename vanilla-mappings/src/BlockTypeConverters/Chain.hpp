#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaChainProperties {
    std::string axis;
    std::string waterlogged;

    static JavaChainProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "axis", "y"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockChainProperties = IronChainStates;

class ChainTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaChainProperties& properties) const {
        BedrockChainProperties state;
        state.pillar_axis = properties.axis.empty() ? "y" : properties.axis;
        // Bedrock 1.26.70.3 replaced minecraft:chain with minecraft:iron_chain
        const std::string targetId = (id == "minecraft:chain") ? "minecraft:iron_chain" : id;
        return toBedrockBlock(targetId, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaChainProperties::fromMap(properties));
    }
};
