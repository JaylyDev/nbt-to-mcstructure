#include "BlockTypeConverters/Multiface.h"

#include "Data/VanillaData.h"

using BedrockMultifaceProperties = ResinClumpStates;

JavaMultifaceProperties JavaMultifaceProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "down"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "up"),
        getProp(props, "waterlogged"),
        getProp(props, "west"),
    };
}

BedrockBlock MultifaceTypeConverter::convertTyped(const std::string& id, const JavaMultifaceProperties& /*properties*/) const {
    BedrockMultifaceProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock MultifaceTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaMultifaceProperties::fromMap(properties));
}
