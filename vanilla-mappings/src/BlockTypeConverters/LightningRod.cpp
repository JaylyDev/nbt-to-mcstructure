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

BedrockBlock LightningRodTypeConverter::convertTyped(const std::string& id, const JavaLightningRodProperties& /*properties*/) const {
    BedrockLightningRodProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock LightningRodTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLightningRodProperties::fromMap(properties));
}
