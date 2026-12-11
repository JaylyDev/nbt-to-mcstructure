#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaAmethystClusterProperties {
    std::string facing;
    std::string waterlogged;

    static JavaAmethystClusterProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "up"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockAmethystClusterProperties = AmethystClusterStates;

class AmethystClusterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaAmethystClusterProperties& properties) const {
        BedrockAmethystClusterProperties states;
        states.minecraft_block_face = properties.facing.empty() ? "up" : properties.facing;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaAmethystClusterProperties::fromMap(properties));
    }
};
