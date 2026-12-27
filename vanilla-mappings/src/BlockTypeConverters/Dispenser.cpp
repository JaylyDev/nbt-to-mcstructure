#include "BlockTypeConverters/Dispenser.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

using BedrockDispenserProperties = DispenserStates;

JavaDispenserProperties JavaDispenserProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "triggered"),
    };
}

BedrockBlock DispenserTypeConverter::convertTyped(const std::string& id, const JavaDispenserProperties& properties) const {
    BedrockDispenserProperties state{};
    state.triggered_bit = false;
    state.facing_direction = FacingDirectionStateConverter::fromFacing(properties.facing);

    if (properties.triggered == "true") {
        state.triggered_bit = true;
    }

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock DispenserTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDispenserProperties::fromMap(properties));
}
