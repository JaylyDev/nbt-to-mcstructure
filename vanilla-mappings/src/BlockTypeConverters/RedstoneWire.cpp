#include "BlockTypeConverters/RedstoneWire.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockRedstoneWireProperties = RedstoneWireStates;

JavaRedstoneWireProperties JavaRedstoneWireProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "east", "none"),
        getProp(props, "north", "none"),
        getProp(props, "power", "0"),
        getProp(props, "south", "none"),
        getProp(props, "west", "none"),
    };
}

BedrockBlock RedstoneWireTypeConverter::convertTyped(const std::string& id, const JavaRedstoneWireProperties& properties) const {
    BedrockRedstoneWireProperties states{};
    states.redstone_east = properties.east;
    states.redstone_north = properties.north;
    states.redstone_signal = parseIntRange<0, 15>(properties.power);
    states.redstone_south = properties.south;
    states.redstone_west = properties.west;
    return toBedrockBlock(id, states);
}

BedrockBlock RedstoneWireTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRedstoneWireProperties::fromMap(properties));
}
