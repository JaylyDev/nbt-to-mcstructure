#include "BlockTypeConverters/SweetBerryBush.h"

#include "Data/VanillaData.h"

using BedrockSweetBerryBushProperties = SweetBerryBushStates;

JavaSweetBerryBushProperties JavaSweetBerryBushProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock SweetBerryBushTypeConverter::convertTyped(const std::string& id, const JavaSweetBerryBushProperties& /*properties*/) const {
    BedrockSweetBerryBushProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock SweetBerryBushTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSweetBerryBushProperties::fromMap(properties));
}
