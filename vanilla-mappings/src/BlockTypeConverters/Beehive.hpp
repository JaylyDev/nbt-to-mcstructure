#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaBeehiveProperties {
    std::string facing;
    std::string honey_level;

    static JavaBeehiveProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "honey_level", "0"),
        };
    }
};

using BedrockBeehiveProperties = BeeNestStates;

class BeehiveTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBeehiveProperties& properties) const {
        BedrockBeehiveProperties states;
        states.direction = 0;

        if (properties.facing == "north") {
            states.direction = 2;
        } else if (properties.facing == "east") {
            states.direction = 3;
        } else if (properties.facing == "south") {
            states.direction = 0;
        } else if (properties.facing == "west") {
            states.direction = 1;
        }

        states.honey_level = parseIntRange<0, 5>(properties.honey_level);
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBeehiveProperties::fromMap(properties));
    }
};
