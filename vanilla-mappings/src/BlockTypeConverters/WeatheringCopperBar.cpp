#include "BlockTypeConverters/WeatheringCopperBar.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringCopperBarProperties = CopperBarsStates;
}

JavaWeatheringCopperBarProperties JavaWeatheringCopperBarProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .east = getProp(props, "east"),
        .north = getProp(props, "north"),
        .south = getProp(props, "south"),
        .waterlogged = getProp(props, "waterlogged"),
        .west = getProp(props, "west"),
    };
}

BedrockBlock WeatheringCopperBarTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperBarProperties& properties) const {
    BedrockWeatheringCopperBarProperties states{};
    states.minecraft_connection_east = properties.east == "true";
    states.minecraft_connection_north = properties.north == "true";
    states.minecraft_connection_south = properties.south == "true";
    states.minecraft_connection_west = properties.west == "true";
    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringCopperBarTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperBarProperties::fromMap(properties));
}
