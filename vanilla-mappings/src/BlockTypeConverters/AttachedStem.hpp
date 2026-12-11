#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaAttachedStemProperties {
    std::string facing;

    static JavaAttachedStemProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", ""),
        };
    }
};

using BedrockAttachedStemProperties = PumpkinStemStates;

class AttachedStemTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaAttachedStemProperties& properties) const {
        BedrockAttachedStemProperties states;
        states.facing_direction = 0;
        states.growth = 7;

        if (properties.facing == "north") {
            states.facing_direction = 2;
        } else if (properties.facing == "south") {
            states.facing_direction = 3;
        } else if (properties.facing == "west") {
            states.facing_direction = 4;
        } else if (properties.facing == "east") {
            states.facing_direction = 5;
        }

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaAttachedStemProperties::fromMap(properties));
    }
};
