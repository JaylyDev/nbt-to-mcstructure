#include "BlockTypeConverters/WeatheringCopperGolemStatue.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWeatheringCopperGolemStatueProperties = CopperGolemStatueStates;
}

JavaWeatheringCopperGolemStatueProperties JavaWeatheringCopperGolemStatueProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .copper_golem_pose = getProp(props, "copper_golem_pose"),
        .facing = getProp(props, "facing"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock WeatheringCopperGolemStatueTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperGolemStatueProperties& properties) const {
    BedrockWeatheringCopperGolemStatueProperties states{};
    states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock(id, states);
}

BedrockBlock WeatheringCopperGolemStatueTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperGolemStatueProperties::fromMap(properties));
}
