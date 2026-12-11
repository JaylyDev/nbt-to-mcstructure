#include "BlockTypeConverters/Wall.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWallProperties = BrickWallStates;
}

JavaWallProperties JavaWallProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .east = getProp(props, "east"),
        .north = getProp(props, "north"),
        .south = getProp(props, "south"),
        .up = getProp(props, "up"),
        .waterlogged = getProp(props, "waterlogged"),
        .west = getProp(props, "west"),
    };
}

std::string WallTypeConverter::mapConnection(const std::string& side) {
    if (side == "low") {
        return "short";
    }
    if (side == "tall") {
        return "tall";
    }
    return "none";
}

BedrockBlock WallTypeConverter::convertTyped(const std::string& id, const JavaWallProperties& properties) const {
    BedrockWallProperties states{};
    states.wall_connection_type_east = mapConnection(properties.east);
    states.wall_connection_type_west = mapConnection(properties.west);
    states.wall_connection_type_south = mapConnection(properties.south);
    states.wall_connection_type_north = mapConnection(properties.north);
    states.wall_post_bit = properties.up != "false";

    return toBedrockBlock(id, states);
}

BedrockBlock WallTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWallProperties::fromMap(properties));
}
