#include "BlockTypeConverters/Command.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

namespace {
using BedrockCommandProperties = ChainCommandBlockStates;
}

JavaCommandProperties JavaCommandProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "conditional", "false"),
        getProp(props, "facing", "down"),
    };
}

BedrockBlock CommandTypeConverter::convertTyped(const std::string& id, const JavaCommandProperties& properties) const {
    BedrockCommandProperties state;
    state.conditional_bit = (properties.conditional == "true");
    state.facing_direction = FacingDirectionStateConverter::fromFacing(properties.facing);

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CommandTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCommandProperties::fromMap(properties));
}
