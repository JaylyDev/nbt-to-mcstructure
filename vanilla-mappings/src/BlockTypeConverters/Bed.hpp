#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBedProperties {
    std::string facing;
    std::string part;
    std::string occupied;

    static JavaBedProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "part", "foot"),
            getProp(props, "occupied", "false"),
        };
    }
};

using BedrockBedProperties = BedStates;

class BedTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& /*id*/, const JavaBedProperties& properties) const {
        BedrockBedProperties states;
        states.direction = 0;
        states.head_piece_bit = false;
        states.occupied_bit = false;

        if (properties.facing == "north") {
            states.direction = 2;
        } else if (properties.facing == "south") {
            states.direction = 0;
        } else if (properties.facing == "east") {
            states.direction = 3;
        } else if (properties.facing == "west") {
            states.direction = 1;
        }

        if (properties.part == "head") {
            states.head_piece_bit = true;
        }

        if (properties.occupied == "true") {
            states.occupied_bit = true;
        }

        return toBedrockBlock("minecraft:bed", states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBedProperties::fromMap(properties));
    }
};
