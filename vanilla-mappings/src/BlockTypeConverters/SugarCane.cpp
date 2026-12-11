#include "BlockTypeConverters/SugarCane.h"

#include "Data/VanillaData.h"

using BedrockSugarCaneProperties = EmptyStates;

JavaSugarCaneProperties JavaSugarCaneProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock SugarCaneTypeConverter::convertTyped(const std::string& id, const JavaSugarCaneProperties& /*properties*/) const {
    BedrockSugarCaneProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock SugarCaneTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSugarCaneProperties::fromMap(properties));
}
