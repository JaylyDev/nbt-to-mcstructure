#include "BlockTypeConverters/Loom.h"

#include "Data/VanillaData.h"

using BedrockLoomProperties = LoomStates;

JavaLoomProperties JavaLoomProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
    };
}

BedrockBlock LoomTypeConverter::convertTyped(const std::string& id, const JavaLoomProperties& properties) const {
    BedrockLoomProperties state{};
    if (properties.facing == "south") {
        state.direction = 0;
    } else if (properties.facing == "west") {
        state.direction = 1;
    } else if (properties.facing == "north") {
        state.direction = 2;
    } else if (properties.facing == "east") {
        state.direction = 3;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock LoomTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLoomProperties::fromMap(properties));
}
