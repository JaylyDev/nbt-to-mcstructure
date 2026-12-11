#include "BlockTypeConverters/Dispenser.h"

#include "Data/VanillaData.h"

using BedrockDispenserProperties = DispenserStates;

JavaDispenserProperties JavaDispenserProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "triggered"),
    };
}

BedrockBlock DispenserTypeConverter::convertTyped(const std::string& id, const JavaDispenserProperties& properties) const {
    BedrockDispenserProperties state{};
    state.triggered_bit = false;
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

    if (properties.triggered == "true") {
        state.triggered_bit = true;
    }

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock DispenserTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDispenserProperties::fromMap(properties));
}
