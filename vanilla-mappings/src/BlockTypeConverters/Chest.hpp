#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaChestProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "type", "single"),
            getProp(props, "facing", "south"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockChestProperties = ChestStates;

class ChestTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaChestProperties& properties) const {
        BedrockChestProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaChestProperties::fromMap(properties));
    }
};
