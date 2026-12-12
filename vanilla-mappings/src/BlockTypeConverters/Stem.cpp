#include "BlockTypeConverters/Stem.h"

#include "Data/VanillaData.h"

using BedrockStemProperties = MelonStemStates;

JavaStemProperties JavaStemProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock StemTypeConverter::convertTyped(const std::string& id, const JavaStemProperties& /*properties*/) const {
    BedrockStemProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock StemTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaStemProperties::fromMap(properties));
}
