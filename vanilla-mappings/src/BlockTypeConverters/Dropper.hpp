#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaDropperProperties {
    std::string facing;
    std::string triggered;

    static JavaDropperProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "triggered"),
        };
    }
};

using BedrockDropperProperties = DropperStates;

class DropperTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDropperProperties& properties) const {
        BedrockDropperProperties state{};
        state.triggered_bit = false;
        state.facing_direction = 0;

        if (properties.facing == "down") {
            state.facing_direction = 0;
        } else if (properties.facing == "up") {
            state.facing_direction = 1;
        } else if (properties.facing == "north") {
            state.facing_direction = 2;
        } else if (properties.facing == "south") {
            state.facing_direction = 3;
        } else if (properties.facing == "west") {
            state.facing_direction = 4;
        } else if (properties.facing == "east") {
            state.facing_direction = 5;
        }

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaDropperProperties::fromMap(properties));
    }
};
