#include "BlockTypeConverters/WeatheringCopperDoor.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringCopperDoorProperties = CopperDoorStates;
}

JavaWeatheringCopperDoorProperties JavaWeatheringCopperDoorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
        .half = getProp(props, "half"),
        .hinge = getProp(props, "hinge"),
        .open = getProp(props, "open"),
        .powered = getProp(props, "powered"),
    };
}

BedrockBlock WeatheringCopperDoorTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperDoorProperties& /*properties*/) const {
    BedrockWeatheringCopperDoorProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock WeatheringCopperDoorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperDoorProperties::fromMap(properties));
}
