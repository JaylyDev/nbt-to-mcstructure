#include "BlockTypeConverters/WeatheringLightningRod.h"
#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockWeatheringLightningRodProperties = LightningRodStates;
}

JavaWeatheringLightningRodProperties JavaWeatheringLightningRodProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
        .powered = getProp(props, "powered"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock WeatheringLightningRodTypeConverter::convertTyped(const std::string& id, const JavaWeatheringLightningRodProperties& properties) const {
    BedrockWeatheringLightningRodProperties states{};
    states.powered_bit = properties.powered == "true";
    states.facing_direction = FacingDirectionStateConverter::fromFacing(properties.facing);

    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringLightningRodTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringLightningRodProperties::fromMap(properties));
}
