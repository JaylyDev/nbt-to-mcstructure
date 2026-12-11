#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCopperChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaCopperChestProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "type", "single"),
            getProp(props, "facing", "south"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockCopperChestProperties = CopperChestStates;

class CopperChestTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCopperChestProperties& properties) const {
        BedrockCopperChestProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCopperChestProperties::fromMap(properties));
    }
};
