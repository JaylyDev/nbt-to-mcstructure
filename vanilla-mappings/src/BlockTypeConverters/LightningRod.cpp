#include "BlockTypeConverters/LightningRod.h"

#include "BlockStateConverters/FacingDirection.h"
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
    state.facing_direction = FacingDirectionStateConverter::fromFacing(properties.facing);

    return toBedrockBlock(id, state);
}

BedrockBlock LightningRodTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLightningRodProperties::fromMap(properties));
}
