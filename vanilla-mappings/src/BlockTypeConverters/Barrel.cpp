#include "BlockTypeConverters/Barrel.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

namespace {
using BedrockBarrelProperties = BarrelStates;
}

JavaBarrelProperties JavaBarrelProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "down"),
        getProp(props, "open", "false"),
    };
}

BedrockBlock BarrelTypeConverter::convertTyped(const std::string& id, const JavaBarrelProperties& properties) const {
    BedrockBarrelProperties states;
    states.open_bit = false;
    states.facing_direction = FacingDirectionStateConverter::fromFacing(properties.facing);

    if (properties.open == "true") {
        states.open_bit = true;
    }

    return toBedrockBlock(id, states);
}

BedrockBlock BarrelTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBarrelProperties::fromMap(properties));
}
