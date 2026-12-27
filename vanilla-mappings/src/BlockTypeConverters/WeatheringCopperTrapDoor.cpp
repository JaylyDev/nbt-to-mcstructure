#include "BlockTypeConverters/WeatheringCopperTrapDoor.h"
#include "BlockStateConverters/Direction.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockWeatheringCopperTrapdoorProperties = CopperTrapdoorStates;
using BedrockWeatheringCopperTrapDoorProperties = BedrockWeatheringCopperTrapdoorProperties;
}

JavaWeatheringCopperTrapdoorProperties JavaWeatheringCopperTrapdoorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
        .half = getProp(props, "half"),
        .open = getProp(props, "open"),
        .powered = getProp(props, "powered"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock WeatheringCopperTrapdoorTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperTrapdoorProperties& properties) const {
    BedrockWeatheringCopperTrapdoorProperties states{};
    states.direction = DirectionStateConverter::fromEastWestSouthNorth(properties.facing);
    states.open_bit = properties.open == "true";
    states.upside_down_bit = properties.half == "top";

    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringCopperTrapdoorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperTrapdoorProperties::fromMap(properties));
}
