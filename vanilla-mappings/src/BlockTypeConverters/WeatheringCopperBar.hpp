#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringCopperBarProperties {
    std::string east;
    std::string north;
    std::string south;
    std::string waterlogged;
    std::string west;

    static JavaWeatheringCopperBarProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .east = getProp(props, "east"),
            .north = getProp(props, "north"),
            .south = getProp(props, "south"),
            .waterlogged = getProp(props, "waterlogged"),
            .west = getProp(props, "west"),
        };
    }
};

using BedrockWeatheringCopperBarProperties = CopperBarsStates;

class WeatheringCopperBarTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperBarProperties& properties) const {
        BedrockWeatheringCopperBarProperties states{};
        states.minecraft_connection_east = properties.east == "true";
        states.minecraft_connection_north = properties.north == "true";
        states.minecraft_connection_south = properties.south == "true";
        states.minecraft_connection_west = properties.west == "true";
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperBarProperties::fromMap(properties));
    }
};
