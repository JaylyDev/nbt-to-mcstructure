#include "BlockTypeConverters/CreakingHeart.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCreakingHeartProperties = CreakingHeartStates;
}

JavaCreakingHeartProperties JavaCreakingHeartProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "axis", "y"),
        getProp(props, "creaking_heart_state", "uprooted"),
        getProp(props, "natural", "false"),
    };
}

BedrockBlock CreakingHeartTypeConverter::convertTyped(const std::string& id, const JavaCreakingHeartProperties& properties) const {
    BedrockCreakingHeartProperties state;
    state.creaking_heart_state = properties.creaking_heart_state.empty() ? "uprooted" : properties.creaking_heart_state;
    state.natural = (properties.natural == "true");
    state.pillar_axis = properties.axis.empty() ? "y" : properties.axis;
    return toBedrockBlock(id, state);
}

BedrockBlock CreakingHeartTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCreakingHeartProperties::fromMap(properties));
}
