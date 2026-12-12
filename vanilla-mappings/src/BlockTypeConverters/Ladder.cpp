#include "BlockTypeConverters/Ladder.h"

#include "Data/VanillaData.h"

using BedrockLadderProperties = LadderStates;

JavaLadderProperties JavaLadderProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock LadderTypeConverter::convertTyped(const std::string& id, const JavaLadderProperties& properties) const {
    BedrockLadderProperties state{};
    if (properties.facing == "north") {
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

BedrockBlock LadderTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLadderProperties::fromMap(properties));
}
