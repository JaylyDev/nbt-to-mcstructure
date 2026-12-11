#include "BlockTypeConverters/FenceGate.h"

#include "Data/VanillaData.h"

using BedrockFenceGateProperties = FenceGateStates;

JavaFenceGateProperties JavaFenceGateProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "in_wall"),
        getProp(props, "open"),
        getProp(props, "powered"),
    };
}

BedrockBlock FenceGateTypeConverter::convertTyped(const std::string& id, const JavaFenceGateProperties& properties) const {
    BedrockFenceGateProperties states{};
    states.minecraft_cardinal_direction = "south";
    states.in_wall_bit = false;
    states.open_bit = false;

    if (properties.facing == "north" || properties.facing == "west" || properties.facing == "east") {
        states.minecraft_cardinal_direction = properties.facing;
    }
    if (properties.in_wall == "true") {
        states.in_wall_bit = true;
    }
    if (properties.open == "true") {
        states.open_bit = true;
    }

    if (id == "minecraft:oak_fence_gate") {
        return toBedrockBlock("minecraft:fence_gate", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock FenceGateTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFenceGateProperties::fromMap(properties));
}
