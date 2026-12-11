#include "BlockTypeConverters/BaseCoralFan.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBaseCoralFanProperties = FireCoralFanStates;
}

JavaBaseCoralFanProperties JavaBaseCoralFanProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock BaseCoralFanTypeConverter::convertTyped(const std::string& id, const JavaBaseCoralFanProperties& /*properties*/) const {
    BedrockBaseCoralFanProperties states;
    states.coral_fan_direction = 0;
    return toBedrockBlock(id, states);
}

BedrockBlock BaseCoralFanTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBaseCoralFanProperties::fromMap(properties));
}
