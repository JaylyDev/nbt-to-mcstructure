#include "BlockTypeConverters/TintedParticleLeaves.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTintedParticleLeavesProperties = OakLeavesStates;
}

JavaTintedParticleLeavesProperties JavaTintedParticleLeavesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .distance = getProp(props, "distance"),
        .persistent = getProp(props, "persistent"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock TintedParticleLeavesTypeConverter::convertTyped(const std::string& id, const JavaTintedParticleLeavesProperties& properties) const {
    BedrockTintedParticleLeavesProperties states{};
    states.persistent_bit = properties.persistent == "true";
    states.update_bit = false;
    return toBedrockBlock(id, states);
}

BedrockBlock TintedParticleLeavesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTintedParticleLeavesProperties::fromMap(properties));
}
