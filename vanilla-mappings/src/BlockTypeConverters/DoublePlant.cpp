#include "BlockTypeConverters/DoublePlant.h"

#include "Data/VanillaData.h"

using BedrockDoublePlantProperties = LargeFernStates;

JavaDoublePlantProperties JavaDoublePlantProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "half"),
    };
}

BedrockBlock DoublePlantTypeConverter::convertTyped(const std::string& id, const JavaDoublePlantProperties& properties) const {
    BedrockDoublePlantProperties state{};
    state.upper_block_bit = (properties.half == "upper");

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock DoublePlantTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDoublePlantProperties::fromMap(properties));
}
