#include "BlockTypeConverters/ParticleLeaves.h"

#include "Data/VanillaData.h"

using BedrockParticleLeavesProperties = CherryLeavesStates;

JavaParticleLeavesProperties JavaParticleLeavesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "distance"),
        getProp(props, "persistent"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock ParticleLeavesTypeConverter::convertTyped(const std::string& id, const JavaParticleLeavesProperties& /*properties*/) const {
    BedrockParticleLeavesProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock ParticleLeavesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaParticleLeavesProperties::fromMap(properties));
}
