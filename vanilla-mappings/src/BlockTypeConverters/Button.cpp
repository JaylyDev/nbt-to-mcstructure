#include "BlockTypeConverters/Button.h"

#include "Data/VanillaData.h"

namespace {
using BedrockButtonProperties = AcaciaButtonStates;
}

JavaButtonProperties JavaButtonProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "face", "ceiling"),
        getProp(props, "facing", "north"),
        getProp(props, "powered", "false"),
    };
}

BedrockBlock ButtonTypeConverter::convertTyped(const std::string& id, const JavaButtonProperties& properties) const {
    BedrockButtonProperties states;
    states.button_pressed_bit = (properties.powered == "true");
    states.facing_direction = 0;

    if (properties.face == "floor") {
        states.facing_direction = 1;
    } else if (properties.face == "wall") {
        if (properties.facing == "north") {
            states.facing_direction = 2;
        } else if (properties.facing == "south") {
            states.facing_direction = 3;
        } else if (properties.facing == "west") {
            states.facing_direction = 4;
        } else if (properties.facing == "east") {
            states.facing_direction = 5;
        }
    }

    if (id == "minecraft:oak_button") {
        return toBedrockBlock("minecraft:wooden_button", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock ButtonTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaButtonProperties::fromMap(properties));
}
