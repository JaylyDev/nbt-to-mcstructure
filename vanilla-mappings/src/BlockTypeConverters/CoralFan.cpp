#include "BlockTypeConverters/CoralFan.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCoralFanProperties = BrainCoralFanStates;
}

JavaCoralFanProperties JavaCoralFanProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CoralFanTypeConverter::convertTyped(const std::string& id, const JavaCoralFanProperties& /*properties*/) const {
    BedrockCoralFanProperties state;
    state.coral_fan_direction = 0;
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CoralFanTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCoralFanProperties::fromMap(properties));
}
