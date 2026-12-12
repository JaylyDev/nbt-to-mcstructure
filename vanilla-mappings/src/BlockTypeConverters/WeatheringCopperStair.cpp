#include "BlockTypeConverters/WeatheringCopperStair.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringCopperStairProperties = CutCopperStairsStates;
}

JavaWeatheringCopperStairProperties JavaWeatheringCopperStairProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
        .half = getProp(props, "half"),
        .shape = getProp(props, "shape"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock WeatheringCopperStairTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperStairProperties& properties) const {
    BedrockWeatheringCopperStairProperties state{};
    state.upside_down_bit = (properties.half == "top");
    state.weirdo_direction = 0;

    if (properties.facing == "west") {
        state.weirdo_direction = 1;
    } else if (properties.facing == "north") {
        state.weirdo_direction = 3;
    } else if (properties.facing == "south") {
        state.weirdo_direction = 2;
    }

    if (properties.shape == "inner_left" || properties.shape == "inner_right" ||
        properties.shape == "outer_left" || properties.shape == "outer_right") {
        state.minecraft_corner = properties.shape;
    } else {
        state.minecraft_corner = "none";
    }
    return toBedrockBlock(id, state);
}

BedrockBlock WeatheringCopperStairTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperStairProperties::fromMap(properties));
}
