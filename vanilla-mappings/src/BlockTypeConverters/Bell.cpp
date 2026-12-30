#include "BlockTypeConverters/Bell.h"

#include "BlockStateConverters/Direction.h"
#include "Data/VanillaData.h"

namespace {
using BedrockBellProperties = BellStates;
}

JavaBellProperties JavaBellProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "attachment", "floor"),
        getProp(props, "facing", "north"),
        getProp(props, "powered", "false"),
    };
}

BedrockBlock BellTypeConverter::convertTyped(const std::string& id, const JavaBellProperties& properties) const {
    BedrockBellProperties states;
    states.attachment = "";
    states.toggle_bit = false;

    states.direction = DirectionStateConverter::fromNorthEastSouthWest(properties.facing);

    // floor = standing, ceiling = hanging, single_wall = side, double_wall = multiple
    if (properties.attachment == "floor") {
        states.attachment = "standing";
    } else if (properties.attachment == "ceiling") {
        states.attachment = "hanging";
    } else if (properties.attachment == "single_wall") {
        states.attachment = "side";
    } else if (properties.attachment == "double_wall") {
        states.attachment = "multiple";
    }

    if (properties.powered == "true") {
        states.toggle_bit = true;
    }

    return toBedrockBlock(id, states);
}

BedrockBlock BellTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBellProperties::fromMap(properties));
}
