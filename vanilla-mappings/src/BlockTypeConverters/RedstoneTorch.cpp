#include "BlockTypeConverters/RedstoneTorch.h"

#include "Data/VanillaData.h"

using BedrockRedstoneTorchProperties = RedstoneTorchStates;

JavaRedstoneTorchProperties JavaRedstoneTorchProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "lit"),
    };
}

BedrockBlock RedstoneTorchTypeConverter::convertTyped(const std::string& id, const JavaRedstoneTorchProperties& /*properties*/) const {
    BedrockRedstoneTorchProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock RedstoneTorchTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRedstoneTorchProperties::fromMap(properties));
}
