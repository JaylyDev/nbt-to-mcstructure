#include "BlockTypeConverters/WitherSkull.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWitherSkullProperties = WitherSkeletonSkullStates;
}

JavaWitherSkullProperties JavaWitherSkullProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .powered = getProp(props, "powered"),
        .rotation = getProp(props, "rotation"),
    };
}

BedrockBlock WitherSkullTypeConverter::convertTyped(const std::string& id, const JavaWitherSkullProperties& /*properties*/) const {
    BedrockWitherSkullProperties state{};
    state.facing_direction = 1;
    return toBedrockBlock(id, state);
}

BedrockBlock WitherSkullTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWitherSkullProperties::fromMap(properties));
}
