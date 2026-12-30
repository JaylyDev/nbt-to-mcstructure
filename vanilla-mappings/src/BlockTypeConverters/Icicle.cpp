#include "BlockTypeConverters/Icicle.h"

#include "BlockStateConverters/DripstoneThickness.h"
#include "Data/VanillaData.h"

using BedrockIcicleProperties = IcicleStates;

JavaIcicleProperties JavaIcicleProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "attached"),
        getProp(props, "thickness"),
        getProp(props, "vertical_direction"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock IcicleTypeConverter::convertTyped(const std::string& id, const JavaIcicleProperties& properties) const {
    BedrockIcicleProperties state{};
    state.attached_bit = (properties.attached == "true");
    state.hanging = (properties.vertical_direction == "down");

    state.dripstone_thickness = DripstoneThicknessStateConverter::fromThickness(properties.thickness);

    return toBedrockBlock(id, state);
}

BedrockBlock IcicleTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaIcicleProperties::fromMap(properties));
}
