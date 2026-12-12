#include "BlockTypeConverters/RedstoneLamp.h"

#include "Data/VanillaData.h"

namespace {
using BedrockRedstoneLampProperties = EmptyStates;
}

JavaRedstoneLampProperties JavaRedstoneLampProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "lit", "false"),
    };
}

BedrockBlock RedstoneLampTypeConverter::convertTyped(const std::string& id, const JavaRedstoneLampProperties& properties) const {
    BedrockRedstoneLampProperties state{};
    const std::string bedrockId = (properties.lit == "true") ? "minecraft:lit_redstone_lamp" : id;
    return toBedrockBlock(bedrockId, state);
}

BedrockBlock RedstoneLampTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRedstoneLampProperties::fromMap(properties));
}
