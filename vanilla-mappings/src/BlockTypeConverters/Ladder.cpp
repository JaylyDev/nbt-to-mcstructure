#include "BlockTypeConverters/Ladder.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

using BedrockLadderProperties = LadderStates;

JavaLadderProperties JavaLadderProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock LadderTypeConverter::convertTyped(const std::string& id, const JavaLadderProperties& properties) const {
    BedrockLadderProperties state{};
    state.facing_direction = FacingDirectionStateConverter::fromHorizontalFacing(properties.facing);
    return toBedrockBlock(id, state);
}

BedrockBlock LadderTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLadderProperties::fromMap(properties));
}
