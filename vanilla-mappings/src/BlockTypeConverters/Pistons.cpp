#include "BlockTypeConverters/Pistons.h"

#include "Data/VanillaData.h"

using BedrockPistonHeadProperties = PistonArmCollisionStates;

JavaPistonProperties JavaPistonProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "type"),
        getProp(props, "short"),
        getProp(props, "extended"),
    };
}

BedrockBlock PistonTypeConverter::convertTyped(const std::string& id, const JavaPistonProperties& properties) const {
    BedrockPistonHeadProperties states{};
    states.facing_direction = 0;

    if (properties.facing == "north") {
        states.facing_direction = 3;
    } else if (properties.facing == "south") {
        states.facing_direction = 2;
    } else if (properties.facing == "west") {
        states.facing_direction = 5;
    } else if (properties.facing == "east") {
        states.facing_direction = 4;
    } else if (properties.facing == "up") {
        states.facing_direction = 1;
    }

    if (properties.type == "sticky") {
        return toBedrockBlock("minecraft:sticky_piston_arm_collision", states);
    }
    if (properties.type == "normal") {
        return toBedrockBlock("minecraft:piston_arm_collision", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock PistonTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPistonProperties::fromMap(properties));
}
