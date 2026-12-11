#include "BlockTypeConverters/EndRod.h"

#include "Data/VanillaData.h"

using BedrockEndRodProperties = EndRodStates;

JavaEndRodProperties JavaEndRodProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
    };
}

BedrockBlock EndRodTypeConverter::convertTyped(const std::string& id, const JavaEndRodProperties& properties) const {
    BedrockEndRodProperties state{};
    state.facing_direction = 0;

    if (properties.facing == "down") {
        state.facing_direction = 0;
    } else if (properties.facing == "up") {
        state.facing_direction = 1;
    } else if (properties.facing == "north") {
        state.facing_direction = 2;
    } else if (properties.facing == "south") {
        state.facing_direction = 3;
    } else if (properties.facing == "west") {
        state.facing_direction = 4;
    } else if (properties.facing == "east") {
        state.facing_direction = 5;
    }

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock EndRodTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaEndRodProperties::fromMap(properties));
}
