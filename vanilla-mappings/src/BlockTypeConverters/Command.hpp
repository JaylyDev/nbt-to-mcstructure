#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCommandProperties {
    std::string conditional;
    std::string facing;

    static JavaCommandProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "conditional", "false"),
            getProp(props, "facing", "down"),
        };
    }
};

using BedrockCommandProperties = ChainCommandBlockStates;

class CommandTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCommandProperties& properties) const {
        BedrockCommandProperties state;
        state.conditional_bit = (properties.conditional == "true");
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
        return convertTyped(id, JavaCommandProperties::fromMap(properties));
    }
};
