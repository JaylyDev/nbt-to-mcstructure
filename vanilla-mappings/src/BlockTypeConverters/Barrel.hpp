#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBarrelProperties {
    std::string facing;
    std::string open;

    static JavaBarrelProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "down"),
            getProp(props, "open", "false"),
        };
    }
};

using BedrockBarrelProperties = BarrelStates;

class BarrelTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBarrelProperties& properties) const {
        BedrockBarrelProperties states;
        states.facing_direction = 0;
        states.open_bit = false;

        if (properties.facing == "north") {
            states.facing_direction = 2;
        } else if (properties.facing == "east") {
            states.facing_direction = 5;
        } else if (properties.facing == "south") {
            states.facing_direction = 3;
        } else if (properties.facing == "west") {
            states.facing_direction = 4;
        } else if (properties.facing == "up") {
            states.facing_direction = 1;
        } else if (properties.facing == "down") {
            states.facing_direction = 0;
        }

        if (properties.open == "true") {
            states.open_bit = true;
        }

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBarrelProperties::fromMap(properties));
    }
};
