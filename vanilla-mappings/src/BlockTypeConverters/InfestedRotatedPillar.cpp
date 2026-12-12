#include "BlockTypeConverters/InfestedRotatedPillar.h"

#include "Data/VanillaData.h"

using BedrockInfestedRotatedPillarProperties = InfestedDeepslateStates;

JavaInfestedRotatedPillarProperties JavaInfestedRotatedPillarProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "axis"),
    };
}

BedrockBlock InfestedRotatedPillarTypeConverter::convertTyped(const std::string& id, const JavaInfestedRotatedPillarProperties& properties) const {
    BedrockInfestedRotatedPillarProperties state{};
    state.pillar_axis = properties.axis.empty() ? "y" : properties.axis;
    return toBedrockBlock(id, state);
}

BedrockBlock InfestedRotatedPillarTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaInfestedRotatedPillarProperties::fromMap(properties));
}
