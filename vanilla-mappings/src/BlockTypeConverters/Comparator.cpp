#include "BlockTypeConverters/Comparator.h"

#include "Data/VanillaData.h"

namespace {
using BedrockComparatorProperties = PoweredComparatorStates;
}

JavaComparatorProperties JavaComparatorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "mode", "compare"),
        getProp(props, "powered", "false"),
    };
}

BedrockBlock ComparatorTypeConverter::convertTyped(const std::string& /*id*/, const JavaComparatorProperties& properties) const {
    BedrockComparatorProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    state.output_lit_bit = (properties.powered == "true");
    state.output_subtract_bit = (properties.mode == "subtract");
    return toBedrockBlock(
        (properties.powered == "true") ? "minecraft:powered_comparator" : "minecraft:unpowered_comparator",
        state
    );
}

BedrockBlock ComparatorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaComparatorProperties::fromMap(properties));
}
