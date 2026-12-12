#include "BlockTypeConverters/Lever.h"

#include "Data/VanillaData.h"

using BedrockLeverProperties = LeverStates;

JavaLeverProperties JavaLeverProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "face"),
        getProp(props, "facing"),
        getProp(props, "powered"),
    };
}

BedrockBlock LeverTypeConverter::convertTyped(const std::string& id, const JavaLeverProperties& /*properties*/) const {
    BedrockLeverProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock LeverTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLeverProperties::fromMap(properties));
}
