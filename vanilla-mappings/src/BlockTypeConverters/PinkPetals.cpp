#include "BlockTypeConverters/PinkPetals.h"

#include "Data/VanillaData.h"

using BedrockPinkPetalsProperties = PinkPetalsStates;

JavaPinkPetalsProperties JavaPinkPetalsProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "flower_amount"),
    };
}

BedrockBlock PinkPetalsTypeConverter::convertTyped(const std::string& id, const JavaPinkPetalsProperties& /*properties*/) const {
    BedrockPinkPetalsProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock PinkPetalsTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPinkPetalsProperties::fromMap(properties));
}
