#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWallProperties {
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaWallProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .east = getProp(props, "east"),
            .north = getProp(props, "north"),
            .south = getProp(props, "south"),
            .up = getProp(props, "up"),
            .waterlogged = getProp(props, "waterlogged"),
            .west = getProp(props, "west"),
        };
    }
};

using BedrockWallProperties = BrickWallStates;

class WallTypeConverter : public BlockTypeConverterBase {
public:
    static std::string mapConnection(const std::string& side) {
        if (side == "low") {
            return "short";
        }
        if (side == "tall") {
            return "tall";
        }
        return "none";
    }

    BedrockBlock convertTyped(const std::string& id, const JavaWallProperties& properties) const {
        BedrockWallProperties states{};
        states.wall_connection_type_east = mapConnection(properties.east);
        states.wall_connection_type_west = mapConnection(properties.west);
        states.wall_connection_type_south = mapConnection(properties.south);
        states.wall_connection_type_north = mapConnection(properties.north);
        states.wall_post_bit = properties.up != "false";

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWallProperties::fromMap(properties));
    }
};
