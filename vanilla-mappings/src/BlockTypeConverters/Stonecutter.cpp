#include "BlockTypeConverters/Stonecutter.h"

#include "Data/VanillaData.h"

using BedrockStonecutterProperties = EmptyStates;

JavaStonecutterProperties JavaStonecutterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
    };
}

BedrockBlock StonecutterTypeConverter::convertTyped(const std::string& id, const JavaStonecutterProperties& /*properties*/) const {
    BedrockStonecutterProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock StonecutterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaStonecutterProperties::fromMap(properties));
}
