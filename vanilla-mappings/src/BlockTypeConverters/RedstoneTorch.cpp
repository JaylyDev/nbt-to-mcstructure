#include "BlockTypeConverters/RedstoneTorch.h"

#include "Data/VanillaData.h"

using BedrockRedstoneTorchProperties = RedstoneTorchStates;

JavaRedstoneTorchProperties JavaRedstoneTorchProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "lit"),
    };
}

BedrockBlock RedstoneTorchTypeConverter::convertTyped(const std::string& /*id*/, const JavaRedstoneTorchProperties& properties) const {
    BedrockRedstoneTorchProperties state{};
    state.torch_facing_direction = "top";
    const std::string bedrockId = (properties.lit == "false")
        ? "minecraft:unlit_redstone_torch"
        : "minecraft:redstone_torch";
    return toBedrockBlock(bedrockId, state);
}

BedrockBlock RedstoneTorchTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRedstoneTorchProperties::fromMap(properties));
}
