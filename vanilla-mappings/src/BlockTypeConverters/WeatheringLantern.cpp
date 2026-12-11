#include "BlockTypeConverters/WeatheringLantern.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringLanternProperties = CopperLanternStates;
}

JavaWeatheringLanternProperties JavaWeatheringLanternProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .hanging = getProp(props, "hanging"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock WeatheringLanternTypeConverter::convertTyped(const std::string& id, const JavaWeatheringLanternProperties& properties) const {
    BedrockWeatheringLanternProperties states{};
    states.hanging = properties.hanging == "true";
    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringLanternTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringLanternProperties::fromMap(properties));
}
