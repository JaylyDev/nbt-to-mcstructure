#include "BlockTypeConverters/UntintedParticleLeaves.h"
#include "Data/VanillaData.h"

namespace {
using BedrockUntintedParticleLeavesProperties = CherryLeavesStates;
}

JavaUntintedParticleLeavesProperties JavaUntintedParticleLeavesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .distance = getProp(props, "distance"),
        .persistent = getProp(props, "persistent"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock UntintedParticleLeavesTypeConverter::convertTyped(const std::string& id, const JavaUntintedParticleLeavesProperties& properties) const {
    BedrockUntintedParticleLeavesProperties states{};
    states.persistent_bit = properties.persistent == "true";
    states.update_bit = false;

    if (id == "minecraft:flowering_azalea_leaves") {
        return toBedrockBlock("minecraft:azalea_leaves_flowered", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock UntintedParticleLeavesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaUntintedParticleLeavesProperties::fromMap(properties));
}
