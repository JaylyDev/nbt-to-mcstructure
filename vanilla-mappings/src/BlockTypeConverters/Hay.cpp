#include "BlockTypeConverters/Hay.h"

#include "Data/VanillaData.h"

using BedrockHayProperties = HayBlockStates;

JavaHayProperties JavaHayProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "axis"),
    };
}

BedrockBlock HayTypeConverter::convertTyped(const std::string& id, const JavaHayProperties& properties) const {
    BedrockHayProperties state{};
    if (!properties.axis.empty()) {
        state.pillar_axis = properties.axis;
    }
    state.deprecated = 0;

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock HayTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaHayProperties::fromMap(properties));
}
