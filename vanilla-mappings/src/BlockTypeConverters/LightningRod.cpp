#include "BlockTypeConverters/LightningRod.h"

#include "Data/VanillaData.h"

using BedrockLightningRodProperties = LightningRodStates;

JavaLightningRodProperties JavaLightningRodProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "powered"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock LightningRodTypeConverter::convertTyped(const std::string& id, const JavaLightningRodProperties& properties) const {
    BedrockLightningRodProperties state{};
    state.powered_bit = (properties.powered == "true");
    state.facing_direction = 0;

    if (properties.facing == "down") {
        state.facing_direction = 0;
    } else if (properties.facing == "up") {
        state.facing_direction = 1;
    } else if (properties.facing == "north") {
        state.facing_direction = 2;
    } else if (properties.facing == "south") {
        state.facing_direction = 3;
    } else if (properties.facing == "west") {
        state.facing_direction = 4;
    } else if (properties.facing == "east") {
        state.facing_direction = 5;
    }

    return toBedrockBlock(id, state);
}

BedrockBlock LightningRodTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLightningRodProperties::fromMap(properties));
}
