#include "BlockTypeConverters/Loom.h"

#include "BlockTypeConverters/StateMapping.h"
#include "Data/VanillaData.h"

using BedrockLoomProperties = LoomStates;

JavaLoomProperties JavaLoomProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
    };
}

BedrockBlock LoomTypeConverter::convertTyped(const std::string& id, const JavaLoomProperties& properties) const {
    BedrockLoomProperties state{};
    state.direction = southWestNorthEastDirection(properties.facing);
    return toBedrockBlock(id, state);
}

BedrockBlock LoomTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLoomProperties::fromMap(properties));
}
