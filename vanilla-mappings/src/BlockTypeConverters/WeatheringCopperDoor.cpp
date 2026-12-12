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

BedrockBlock WeatheringCopperDoorTypeConverter::convertTyped(const std::string& id, const JavaWeatheringCopperDoorProperties& properties) const {
    BedrockWeatheringCopperDoorProperties state{};
    state.minecraft_cardinal_direction = "south";
    if (properties.facing == "north") {
        state.minecraft_cardinal_direction = "east";
    } else if (properties.facing == "east") {
        state.minecraft_cardinal_direction = "south";
    } else if (properties.facing == "south") {
        state.minecraft_cardinal_direction = "west";
    } else if (properties.facing == "west") {
        state.minecraft_cardinal_direction = "north";
    }

    state.door_hinge_bit = (properties.hinge == "right");
    state.open_bit = (properties.open == "true");
    state.upper_block_bit = (properties.half == "upper");
    return toBedrockBlock(id, state);
}

BedrockBlock WeatheringCopperDoorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeatheringCopperDoorProperties::fromMap(properties));
}
