#include "BlockTypeConverters/Command.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCommandProperties = ChainCommandBlockStates;
}

JavaCommandProperties JavaCommandProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "conditional", "false"),
        getProp(props, "facing", "down"),
    };
}

BedrockBlock CommandTypeConverter::convertTyped(const std::string& id, const JavaCommandProperties& properties) const {
    BedrockCommandProperties state;
    state.conditional_bit = (properties.conditional == "true");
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

BedrockBlock CommandTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCommandProperties::fromMap(properties));
}
