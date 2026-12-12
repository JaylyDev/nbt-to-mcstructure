#include "BlockTypeConverters/WeatheringCopperTrapDoor.h"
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
    states.direction = 0;
    states.open_bit = properties.open == "true";
    states.upside_down_bit = properties.half == "top";

    if (properties.facing == "east") {
        states.direction = 0;
    } else if (properties.facing == "west") {
        states.direction = 1;
    } else if (properties.facing == "south") {
        states.direction = 2;
    } else if (properties.facing == "north") {
        states.direction = 3;
    }

    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringCopperTrapdoorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperTrapdoorProperties::fromMap(properties));
}
