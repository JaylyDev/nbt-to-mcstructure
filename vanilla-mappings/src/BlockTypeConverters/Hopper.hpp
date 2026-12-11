#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaHopperProperties {
    std::string enabled;
    std::string facing;

    static JavaHopperProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "enabled"),
            getProp(props, "facing"),
        };
    }
};

using BedrockHopperProperties = HopperStates;

class HopperTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHopperProperties& properties) const {
        BedrockHopperProperties state{};
        state.facing_direction = 0;
        state.toggle_bit = false;

        // implement
        if (properties.facing == "down") {
            state.facing_direction = 0;
        } else if (properties.facing == "north") {
            state.facing_direction = 2;
        } else if (properties.facing == "south") {
            state.facing_direction = 3;
        } else if (properties.facing == "west") {
            state.facing_direction = 4;
        } else if (properties.facing == "east") {
            state.facing_direction = 5;
        }

        if (properties.enabled == "true") {
            state.toggle_bit = true;
        }

        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaHopperProperties::fromMap(properties));
    }
};
