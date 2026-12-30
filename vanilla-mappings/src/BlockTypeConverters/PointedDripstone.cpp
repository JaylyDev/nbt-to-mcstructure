#include "BlockTypeConverters/PointedDripstone.h"

#include "BlockStateConverters/DripstoneThickness.h"
#include "Data/VanillaData.h"

using BedrockPointedDripstoneProperties = PointedDripstoneStates;

JavaPointedDripstoneProperties JavaPointedDripstoneProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "thickness"),
        getProp(props, "vertical_direction"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock PointedDripstoneTypeConverter::convertTyped(const std::string& id, const JavaPointedDripstoneProperties& properties) const {
    BedrockPointedDripstoneProperties state{};
    state.dripstone_thickness = DripstoneThicknessStateConverter::fromThickness(properties.thickness);
    state.hanging = (properties.vertical_direction == "down");
    return toBedrockBlock(id, state);
}

BedrockBlock PointedDripstoneTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPointedDripstoneProperties::fromMap(properties));
}
