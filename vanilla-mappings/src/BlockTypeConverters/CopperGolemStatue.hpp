#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCopperGolemStatueProperties {
    std::string copper_golem_pose;
    std::string facing;
    std::string waterlogged;

    static JavaCopperGolemStatueProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "copper_golem_pose", "standing"),
            getProp(props, "facing", "south"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockCopperGolemStatueProperties = CopperGolemStatueStates;

class CopperGolemStatueTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCopperGolemStatueProperties& properties) const {
        BedrockCopperGolemStatueProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCopperGolemStatueProperties::fromMap(properties));
    }
};
