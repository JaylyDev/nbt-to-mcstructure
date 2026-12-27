#include "BlockTypeConverters/SulfurSpike.h"

#include "BlockStateConverters/DripstoneThickness.h"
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
    states.dripstone_thickness = DripstoneThicknessStateConverter::fromThickness(properties.thickness);
    states.hanging = (properties.vertical_direction == "down");
    return toBedrockBlock(id, states);
}

BedrockBlock SulfurSpikeTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSulfurSpikeProperties::fromMap(properties));
}
