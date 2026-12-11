#include "BlockTypeConverters/Crafter.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCrafterProperties = CrafterStates;
}

JavaCrafterProperties JavaCrafterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "crafting", "false"),
        getProp(props, "orientation", "north_up"),
        getProp(props, "triggered", "false"),
    };
}

BedrockBlock CrafterTypeConverter::convertTyped(const std::string& id, const JavaCrafterProperties& properties) const {
    BedrockCrafterProperties state;
    state.crafting = (properties.crafting == "true");
    state.orientation = properties.orientation.empty() ? "north_up" : properties.orientation;
    state.triggered_bit = (properties.triggered == "true");
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CrafterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCrafterProperties::fromMap(properties));
}
