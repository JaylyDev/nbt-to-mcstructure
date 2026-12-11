#include "BlockTypeConverters/NetherPortal.h"

#include "Data/VanillaData.h"

using BedrockNetherPortalProperties = EmptyStates;

JavaNetherPortalProperties JavaNetherPortalProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "axis"),
    };
}

BedrockBlock NetherPortalTypeConverter::convertTyped(const std::string& id, const JavaNetherPortalProperties& /*properties*/) const {
    BedrockNetherPortalProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock NetherPortalTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaNetherPortalProperties::fromMap(properties));
}
