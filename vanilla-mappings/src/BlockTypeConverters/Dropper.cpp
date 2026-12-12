#include "BlockTypeConverters/Dropper.h"

#include "Data/VanillaData.h"

using BedrockDropperProperties = DropperStates;

JavaDropperProperties JavaDropperProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "triggered"),
    };
}

BedrockBlock DropperTypeConverter::convertTyped(const std::string& id, const JavaDropperProperties& properties) const {
    BedrockDropperProperties state{};
    state.triggered_bit = (properties.triggered == "true");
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

    return toBedrockBlock(id, state);
}

BedrockBlock DropperTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDropperProperties::fromMap(properties));
}
