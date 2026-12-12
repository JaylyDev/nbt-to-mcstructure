#include "BlockTypeConverters/Multiface.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockMultifaceProperties = ResinClumpStates;

JavaMultifaceProperties JavaMultifaceProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "down"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "up"),
        getProp(props, "waterlogged"),
        getProp(props, "west"),
    };
}

BedrockBlock MultifaceTypeConverter::convertTyped(const std::string& id, const JavaMultifaceProperties& properties) const {
    BedrockMultifaceProperties state{};
    int bits = 0;
    if (properties.east == "true") bits += 32;
    if (properties.north == "true") bits += 16;
    if (properties.west == "true") bits += 8;
    if (properties.south == "true") bits += 4;
    if (properties.up == "true") bits += 2;
    if (properties.down == "true") bits += 1;
    state.multi_face_direction_bits = IntRange<0, 63>::fromRuntime(bits);
    return toBedrockBlock(id, state);
}

BedrockBlock MultifaceTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaMultifaceProperties::fromMap(properties));
}
