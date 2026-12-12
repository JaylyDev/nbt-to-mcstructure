#include "BlockTypeConverters/Lever.h"

#include "Data/VanillaData.h"

using BedrockLeverProperties = LeverStates;

JavaLeverProperties JavaLeverProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "face"),
        getProp(props, "facing"),
        getProp(props, "powered"),
    };
}

BedrockBlock LeverTypeConverter::convertTyped(const std::string& id, const JavaLeverProperties& properties) const {
    BedrockLeverProperties state{};
    state.open_bit = (properties.powered == "true");
    if (properties.face == "wall") {
        if (!properties.facing.empty()) {
            state.lever_direction = properties.facing;
        }
    } else if (properties.face == "floor") {
        state.lever_direction = (properties.facing == "north" || properties.facing == "south") ? "up_north_south" : "up_east_west";
    } else if (properties.face == "ceiling") {
        state.lever_direction = (properties.facing == "north" || properties.facing == "south") ? "down_north_south" : "down_east_west";
    }
    return toBedrockBlock(id, state);
}

BedrockBlock LeverTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLeverProperties::fromMap(properties));
}
