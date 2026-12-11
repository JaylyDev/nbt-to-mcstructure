#include "BlockTypeConverters/SulfurSpike.h"

#include "Data/VanillaData.h"

using BedrockSulfurSpikeProperties = SulfurSpikeStates;

JavaSulfurSpikeProperties JavaSulfurSpikeProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "thickness", "tip"),
        getProp(props, "vertical_direction", "up"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock SulfurSpikeTypeConverter::convertTyped(const std::string& id, const JavaSulfurSpikeProperties& properties) const {
    BedrockSulfurSpikeProperties states{};
    if (properties.thickness == "tip_merge") {
        states.dripstone_thickness = "merge";
    } else if (!properties.thickness.empty()) {
        states.dripstone_thickness = properties.thickness;
    } else {
        states.dripstone_thickness = "tip";
    }
    states.hanging = (properties.vertical_direction == "down");
    return toBedrockBlock(id, states);
}

BedrockBlock SulfurSpikeTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSulfurSpikeProperties::fromMap(properties));
}
