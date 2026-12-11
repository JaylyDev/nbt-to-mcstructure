#include "BlockTypeConverters/Repeater.h"

#include "Data/VanillaData.h"

using BedrockRepeaterProperties = PoweredRepeaterStates;

JavaRepeaterProperties JavaRepeaterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "delay"),
        getProp(props, "facing"),
        getProp(props, "locked"),
        getProp(props, "powered"),
    };
}

BedrockBlock RepeaterTypeConverter::convertTyped(const std::string& id, const JavaRepeaterProperties& /*properties*/) const {
    BedrockRepeaterProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock RepeaterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRepeaterProperties::fromMap(properties));
}
