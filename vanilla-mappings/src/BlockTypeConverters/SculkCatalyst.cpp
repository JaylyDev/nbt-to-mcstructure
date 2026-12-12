#include "BlockTypeConverters/SculkCatalyst.h"

#include "Data/VanillaData.h"

using BedrockSculkCatalystProperties = SculkCatalystStates;

JavaSculkCatalystProperties JavaSculkCatalystProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "bloom"),
    };
}

BedrockBlock SculkCatalystTypeConverter::convertTyped(const std::string& id, const JavaSculkCatalystProperties& /*properties*/) const {
    BedrockSculkCatalystProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock SculkCatalystTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSculkCatalystProperties::fromMap(properties));
}
