#include "BlockTypeConverters/WeatheringCopperBulb.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringCopperBulbProperties = CopperBulbStates;
}

JavaWeatheringCopperBulbProperties JavaWeatheringCopperBulbProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .lit = getProp(props, "lit"),
        .powered = getProp(props, "powered"),
    };
}

BedrockBlock WeatheringCopperBulbTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperBulbProperties& properties) const {
    BedrockWeatheringCopperBulbProperties state{};
    state.lit = (properties.lit == "true");
    state.powered_bit = (properties.powered == "true");
    return toBedrockBlock(id, state);
}

BedrockBlock WeatheringCopperBulbTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperBulbProperties::fromMap(properties));
}
