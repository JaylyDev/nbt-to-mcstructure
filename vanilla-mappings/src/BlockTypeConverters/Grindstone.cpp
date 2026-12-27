#include "BlockTypeConverters/Grindstone.h"

#include "BlockStateConverters/Direction.h"
#include "Data/VanillaData.h"

using BedrockGrindstoneProperties = GrindstoneStates;

JavaGrindstoneProperties JavaGrindstoneProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "face"),
        getProp(props, "facing"),
    };
}

BedrockBlock GrindstoneTypeConverter::convertTyped(const std::string& id, const JavaGrindstoneProperties& properties) const {
    BedrockGrindstoneProperties state{};
    state.attachment = "standing";
    state.direction = DirectionStateConverter::fromSouthWestNorthEast(properties.facing);

    if (properties.face == "floor") {
        state.attachment = "standing";
    } else if (properties.face == "wall") {
        state.attachment = "side";
    } else if (properties.face == "ceiling") {
        state.attachment = "hanging";
    }

    return toBedrockBlock(id, state);
}

BedrockBlock GrindstoneTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaGrindstoneProperties::fromMap(properties));
}
