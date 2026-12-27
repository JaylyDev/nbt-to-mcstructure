#include "BlockTypeConverters/Bed.h"

#include "BlockStateConverters/Direction.h"
#include "Data/VanillaData.h"

namespace {
using BedrockBedProperties = BedStates;
}

JavaBedProperties JavaBedProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "part", "foot"),
        getProp(props, "occupied", "false"),
    };
}

BedrockBlock BedTypeConverter::convertTyped(const std::string& /*id*/, const JavaBedProperties& properties) const {
    BedrockBedProperties states;
    states.head_piece_bit = false;
    states.occupied_bit = false;
    states.direction = DirectionStateConverter::fromSouthWestNorthEast(properties.facing);

    if (properties.part == "head") {
        states.head_piece_bit = true;
    }

    if (properties.occupied == "true") {
        states.occupied_bit = true;
    }

    return toBedrockBlock("minecraft:bed", states);
}

BedrockBlock BedTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBedProperties::fromMap(properties));
}
