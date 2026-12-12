#include "BlockTypeConverters/PressurePlate.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockPressurePlateProperties = StonePressurePlateStates;
using BedrockWeightedPressurePlateProperties = HeavyWeightedPressurePlateStates;

JavaPressurePlateProperties JavaPressurePlateProperties::fromMap(const JavaPropertiesMap& props) {
    return {getProp(props, "powered", "false")};
}

JavaWeightedPressurePlateProperties JavaWeightedPressurePlateProperties::fromMap(const JavaPropertiesMap& props) {
    return {getProp(props, "power", "0")};
}

BedrockBlock PressurePlateTypeConverter::convertTyped(const std::string& id, const JavaPressurePlateProperties& properties) const {
    BedrockPressurePlateProperties states{};
    states.redstone_signal = 0;

    if (properties.powered == "true") {
        states.redstone_signal = 15;
    } else if (properties.powered == "false") {
        states.redstone_signal = 0;
    }

    if (id == "minecraft:oak_pressure_plate") {
        return toBedrockBlock("minecraft:wooden_pressure_plate", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock PressurePlateTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPressurePlateProperties::fromMap(properties));
}

BedrockBlock WeightedPressurePlateTypeConverter::convertTyped(const std::string& id, const JavaWeightedPressurePlateProperties& properties) const {
    BedrockWeightedPressurePlateProperties states{};
    states.redstone_signal = parseIntRange<0, 15>(properties.power);
    return toBedrockBlock(id, states);
}

BedrockBlock WeightedPressurePlateTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeightedPressurePlateProperties::fromMap(properties));
}
