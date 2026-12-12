#include "BlockTypeConverters/Stem.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockStemProperties = MelonStemStates;

JavaStemProperties JavaStemProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock StemTypeConverter::convertTyped(const std::string& id, const JavaStemProperties& properties) const {
    BedrockStemProperties state{};
    state.facing_direction = 0;
    state.growth = properties.age.empty() ? IntRange<0, 7>{0} : parseIntRange<0, 7>(properties.age);
    return toBedrockBlock(id, state);
}

BedrockBlock StemTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaStemProperties::fromMap(properties));
}
