#include "BlockTypeConverters/Liquid.h"

#include "Data/VanillaData.h"

using BedrockLiquidProperties = LavaStates;

JavaLiquidProperties JavaLiquidProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "level", "0"),
    };
}

BedrockBlock LiquidTypeConverter::convertTyped(const std::string& id, const JavaLiquidProperties& /*properties*/) const {
    BedrockLiquidProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock LiquidTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLiquidProperties::fromMap(properties));
}
