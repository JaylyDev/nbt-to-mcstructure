#include "BlockTypeConverters/Vine.h"
#include "Data/VanillaData.h"

namespace {
using BedrockVineProperties = VineStates;
}

JavaVineProperties JavaVineProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .east = getProp(props, "east"),
        .north = getProp(props, "north"),
        .south = getProp(props, "south"),
        .up = getProp(props, "up"),
        .west = getProp(props, "west"),
    };
}

BedrockBlock VineTypeConverter::convertTyped(const std::string& id, const JavaVineProperties& /*properties*/) const {
    BedrockVineProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock VineTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaVineProperties::fromMap(properties));
}
