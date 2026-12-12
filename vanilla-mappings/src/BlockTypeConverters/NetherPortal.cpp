#include "BlockTypeConverters/NetherPortal.h"

#include "Data/VanillaData.h"

using BedrockNetherPortalProperties = PortalStates;

JavaNetherPortalProperties JavaNetherPortalProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "axis"),
    };
}

BedrockBlock NetherPortalTypeConverter::convertTyped(const std::string& /*id*/, const JavaNetherPortalProperties& properties) const {
    BedrockNetherPortalProperties state{};
    state.portal_axis = properties.axis.empty() ? "unknown" : properties.axis;
    return toBedrockBlock("minecraft:portal", state);
}

BedrockBlock NetherPortalTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaNetherPortalProperties::fromMap(properties));
}
