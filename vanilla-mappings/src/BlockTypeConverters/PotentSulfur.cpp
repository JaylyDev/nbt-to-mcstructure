#include "BlockTypeConverters/PotentSulfur.h"

#include "Data/VanillaData.h"

using BedrockPotentSulfurProperties = PotentSulfurStates;

JavaPotentSulfurProperties JavaPotentSulfurProperties::fromMap(const JavaPropertiesMap& props) {
    return {getProp(props, "potent_sulfur_state", "dry")};
}

BedrockBlock PotentSulfurTypeConverter::convertTyped(const std::string& id, const JavaPotentSulfurProperties& properties) const {
    BedrockPotentSulfurProperties states{};
    states.potent_sulfur_state = properties.potent_sulfur_state.empty() ? "dry" : properties.potent_sulfur_state;
    return toBedrockBlock(id, states);
}

BedrockBlock PotentSulfurTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPotentSulfurProperties::fromMap(properties));
}
