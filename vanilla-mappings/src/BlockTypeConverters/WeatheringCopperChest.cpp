#include "BlockTypeConverters/WeatheringCopperChest.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringCopperChestProperties = CopperChestStates;
}

JavaWeatheringCopperChestProperties JavaWeatheringCopperChestProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .type = getProp(props, "type"),
        .facing = getProp(props, "facing"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock WeatheringCopperChestTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperChestProperties& properties) const {
    BedrockWeatheringCopperChestProperties states{};
    states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringCopperChestTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperChestProperties::fromMap(properties));
}
