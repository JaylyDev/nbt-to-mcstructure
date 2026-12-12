#include "BlockTypeConverters/RespawnAnchor.h"

#include "Data/VanillaData.h"

using BedrockRespawnAnchorProperties = RespawnAnchorStates;

JavaRespawnAnchorProperties JavaRespawnAnchorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "charges"),
    };
}

BedrockBlock RespawnAnchorTypeConverter::convertTyped(const std::string& id, const JavaRespawnAnchorProperties& properties) const {
    BedrockRespawnAnchorProperties state{};
    state.respawn_anchor_charge = properties.charges.empty() ? IntRange<0, 4>{0} : parseIntRange<0, 4>(properties.charges);
    return toBedrockBlock(id, state);
}

BedrockBlock RespawnAnchorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRespawnAnchorProperties::fromMap(properties));
}
