#include "BlockTypeConverters/CoralWallFan.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCoralWallFanProperties = FireCoralWallFanStates;
}

JavaCoralWallFanProperties JavaCoralWallFanProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "west"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CoralWallFanTypeConverter::convertTyped(const std::string& id, const JavaCoralWallFanProperties& properties) const {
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

BedrockBlock CoralWallFanTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCoralWallFanProperties::fromMap(properties));
}
