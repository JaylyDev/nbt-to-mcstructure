#include "BlockTypeConverters/Trapdoor.h"
#include "BlockStateConverters/Direction.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockTrapdoorProperties = AcaciaTrapdoorStates;
}

JavaTrapdoorProperties JavaTrapdoorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
        .half = getProp(props, "half"),
        .open = getProp(props, "open"),
        .powered = getProp(props, "powered"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock TrapdoorTypeConverter::convertTyped(const std::string& id, const JavaTrapdoorProperties& properties) const {
    BedrockTrapdoorProperties states{};
    states.direction = DirectionStateConverter::fromEastWestSouthNorth(properties.facing);
    states.open_bit = properties.open == "true";
    states.upside_down_bit = properties.half == "top";

    if (id == "minecraft:oak_trapdoor") {
        return toBedrockBlock("minecraft:trapdoor", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock TrapdoorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTrapdoorProperties::fromMap(properties));
}
