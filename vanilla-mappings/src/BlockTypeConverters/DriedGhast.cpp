#include "BlockTypeConverters/DriedGhast.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockDriedGhastProperties = DriedGhastStates;

JavaDriedGhastProperties JavaDriedGhastProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "hydration", "0"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock DriedGhastTypeConverter::convertTyped(const std::string& id, const JavaDriedGhastProperties& properties) const {
    BedrockDriedGhastProperties state{};
    if (!properties.facing.empty()) {
        state.minecraft_cardinal_direction = properties.facing;
    }
    state.rehydration_level = parseIntRange<0, 3>(properties.hydration);
    return toBedrockBlock(id, state);
}

BedrockBlock DriedGhastTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDriedGhastProperties::fromMap(properties));
}
