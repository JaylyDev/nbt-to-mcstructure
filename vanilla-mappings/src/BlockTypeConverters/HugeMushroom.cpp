#include "BlockTypeConverters/HugeMushroom.h"

#include "Data/VanillaData.h"

using BedrockHugeMushroomProperties = BrownMushroomBlockStates;

JavaHugeMushroomProperties JavaHugeMushroomProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "down"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "up"),
        getProp(props, "west"),
    };
}

BedrockBlock HugeMushroomTypeConverter::convertTyped(const std::string& id, const JavaHugeMushroomProperties& properties) const {
    BedrockHugeMushroomProperties state{};
    state.huge_mushroom_bits = 0;

    if (properties.down == "true" || (properties.east == "true" && properties.north == "true" && properties.south == "true")) {
        state.huge_mushroom_bits = 14;
    }

    return toBedrockBlock(id, state);
}

BedrockBlock HugeMushroomTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaHugeMushroomProperties::fromMap(properties));
}
