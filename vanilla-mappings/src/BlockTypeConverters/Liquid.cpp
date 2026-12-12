#include "BlockTypeConverters/Liquid.h"

#include "Data/VanillaData.h"

using BedrockLiquidProperties = LavaStates;

JavaLiquidProperties JavaLiquidProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "level", "0"),
    };
}

BedrockBlock LiquidTypeConverter::convertTyped(const std::string& id, const JavaLiquidProperties& properties) const {
    const IntRange<0, 15> levelRange = properties.level.empty() ? IntRange<0, 15>{0} : parseIntRange<0, 15>(properties.level);
    BedrockLiquidProperties state{};
    state.liquid_depth = levelRange;
    std::string bedrockId = id;
    if (levelRange.value() != 0) {
        if (id == "minecraft:water") {
            bedrockId = "minecraft:flowing_water";
        } else if (id == "minecraft:lava") {
            bedrockId = "minecraft:flowing_lava";
        }
    }
    return toBedrockBlock(bedrockId, state);
}

BedrockBlock LiquidTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLiquidProperties::fromMap(properties));
}
