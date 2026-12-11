#include "BlockTypeConverters/CandleCake.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCandleCakeProperties = BlackCandleCakeStates;
}

JavaCandleCakeProperties JavaCandleCakeProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "lit", "false"),
    };
}

BedrockBlock CandleCakeTypeConverter::convertTyped(const std::string& id, const JavaCandleCakeProperties& properties) const {
    BedrockCandleCakeProperties state;
    state.lit = (properties.lit == "true");
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CandleCakeTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCandleCakeProperties::fromMap(properties));
}
