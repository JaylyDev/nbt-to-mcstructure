#include "BlockTypeConverters/Dropper.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

using BedrockDropperProperties = DropperStates;

JavaDropperProperties JavaDropperProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "triggered"),
    };
}

BedrockBlock DropperTypeConverter::convertTyped(const std::string& id, const JavaDropperProperties& properties) const {
    BedrockDropperProperties state{};
    state.triggered_bit = (properties.triggered == "true");
    state.facing_direction = FacingDirectionStateConverter::fromFacing(properties.facing);

    return toBedrockBlock(id, state);
}

BedrockBlock DropperTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDropperProperties::fromMap(properties));
}
