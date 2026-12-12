#include "BlockTypeConverters/DecoratedPot.h"

#include "Data/VanillaData.h"

using BedrockDecoratedPotProperties = DecoratedPotStates;

JavaDecoratedPotProperties JavaDecoratedPotProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "cracked"),
        getProp(props, "facing"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock DecoratedPotTypeConverter::convertTyped(const std::string& id, const JavaDecoratedPotProperties& properties) const {
    BedrockDecoratedPotProperties state{};
    state.direction = 0;

    if (properties.facing == "north") {
        state.direction = 0;
    } else if (properties.facing == "south") {
        state.direction = 2;
    } else if (properties.facing == "east") {
        state.direction = 3;
    } else if (properties.facing == "west") {
        state.direction = 1;
    }

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock DecoratedPotTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDecoratedPotProperties::fromMap(properties));
}
