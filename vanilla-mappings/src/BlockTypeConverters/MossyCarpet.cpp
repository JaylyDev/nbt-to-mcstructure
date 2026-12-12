#include "BlockTypeConverters/MossyCarpet.h"

#include "Data/VanillaData.h"

using BedrockMossyCarpetProperties = PaleMossCarpetStates;

namespace {
std::string mapCarpetSide(const std::string& side) {
    if (side == "low") {
        return "short";
    }
    if (side == "tall") {
        return "tall";
    }
    return "none";
}
}

JavaMossyCarpetProperties JavaMossyCarpetProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "bottom"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "west"),
    };
}

BedrockBlock MossyCarpetTypeConverter::convertTyped(const std::string& id, const JavaMossyCarpetProperties& properties) const {
    BedrockMossyCarpetProperties state{};
    state.upper_block_bit = (properties.bottom == "false");
    state.pale_moss_carpet_side_east = mapCarpetSide(properties.east);
    state.pale_moss_carpet_side_north = mapCarpetSide(properties.north);
    state.pale_moss_carpet_side_south = mapCarpetSide(properties.south);
    state.pale_moss_carpet_side_west = mapCarpetSide(properties.west);
    return toBedrockBlock(id, state);
}

BedrockBlock MossyCarpetTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaMossyCarpetProperties::fromMap(properties));
}
