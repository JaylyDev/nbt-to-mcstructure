#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCoralWallFanProperties {
    std::string facing;
    std::string waterlogged;

    static JavaCoralWallFanProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "west"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockCoralWallFanProperties = FireCoralWallFanStates;

class CoralWallFanTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCoralWallFanProperties& properties) const {
        BedrockCoralWallFanProperties states;
        states.coral_direction = 0;

        if (properties.facing == "north") {
            states.coral_direction = 2;
        } else if (properties.facing == "south") {
            states.coral_direction = 3;
        } else if (properties.facing == "west") {
            states.coral_direction = 0;
        } else if (properties.facing == "east") {
            states.coral_direction = 1;
        }

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCoralWallFanProperties::fromMap(properties));
    }
};
