#include "BlockTypeConverters/Barrel.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBarrelProperties = BarrelStates;
}

JavaBarrelProperties JavaBarrelProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "down"),
        getProp(props, "open", "false"),
    };
}

BedrockBlock BarrelTypeConverter::convertTyped(const std::string& id, const JavaBarrelProperties& properties) const {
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

BedrockBlock BarrelTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBarrelProperties::fromMap(properties));
}
