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

BedrockBlock WeatheringCopperStairTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperStairProperties& /*properties*/) const {
    BedrockWeatheringCopperStairProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock WeatheringCopperStairTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperStairProperties::fromMap(properties));
}
