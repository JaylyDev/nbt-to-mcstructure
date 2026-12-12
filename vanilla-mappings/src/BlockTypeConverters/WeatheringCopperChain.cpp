#include "BlockTypeConverters/WeatheringCopperChain.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringCopperChainProperties = CopperChainStates;
}

JavaWeatheringCopperChainProperties JavaWeatheringCopperChainProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .axis = getProp(props, "axis"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock WeatheringCopperChainTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperChainProperties& properties) const {
    BedrockWeatheringCopperChainProperties states{};
    states.pillar_axis = properties.axis.empty() ? "y" : properties.axis;
    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringCopperChainTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperChainProperties::fromMap(properties));
}
