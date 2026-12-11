#include "BlockTypeConverters/EndPortalFrame.h"

#include "Data/VanillaData.h"

using BedrockEndPortalFrameProperties = EndPortalFrameStates;

JavaEndPortalFrameProperties JavaEndPortalFrameProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "eye"),
        getProp(props, "facing"),
    };
}

BedrockBlock EndPortalFrameTypeConverter::convertTyped(const std::string& id, const JavaEndPortalFrameProperties& properties) const {
    BedrockEndPortalFrameProperties state{};
    if (!properties.facing.empty()) {
        state.minecraft_cardinal_direction = properties.facing;
    }
    state.end_portal_eye_bit = (properties.eye == "true");

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock EndPortalFrameTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaEndPortalFrameProperties::fromMap(properties));
}
