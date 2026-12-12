#include "BlockTypeConverters/Fire.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockFireProperties = FireStates;

JavaFireProperties JavaFireProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "up"),
        getProp(props, "west"),
    };
}

BedrockBlock FireTypeConverter::convertTyped(const std::string& id, const JavaFireProperties& properties) const {
    BedrockFireProperties state{};
    state.age = parseIntRange<0, 15>(properties.age);
    state.minecraft_connection_east = (properties.east == "true");
    state.minecraft_connection_north = (properties.north == "true");
    state.minecraft_connection_south = (properties.south == "true");
    state.minecraft_connection_up = (properties.up == "true");
    state.minecraft_connection_west = (properties.west == "true");

    return toBedrockBlock(id, state);
}

BedrockBlock FireTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFireProperties::fromMap(properties));
}
