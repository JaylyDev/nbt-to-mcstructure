#include "BlockTypeConverters/Vine.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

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

BedrockBlock VineTypeConverter::convertTyped(const std::string& id, const JavaVineProperties& properties) const {
    BedrockVineProperties state{};
    int bits = 0;
    if (properties.south == "true") bits += 1;
    if (properties.west == "true") bits += 2;
    if (properties.north == "true") bits += 4;
    if (properties.east == "true") bits += 8;
    state.vine_direction_bits = IntRange<0, 15>::fromRuntime(bits);
    return toBedrockBlock(id, state);
}

BedrockBlock VineTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaVineProperties::fromMap(properties));
}
