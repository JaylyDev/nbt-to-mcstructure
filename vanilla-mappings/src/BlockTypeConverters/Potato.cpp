#include "BlockTypeConverters/Potato.h"

#include "Data/VanillaData.h"

using BedrockPotatoProperties = PotatoesStates;

JavaPotatoProperties JavaPotatoProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock PotatoTypeConverter::convertTyped(const std::string& id, const JavaPotatoProperties& /*properties*/) const {
    BedrockPotatoProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock PotatoTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPotatoProperties::fromMap(properties));
}
