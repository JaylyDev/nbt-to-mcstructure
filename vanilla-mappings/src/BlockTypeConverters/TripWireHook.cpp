#include "BlockTypeConverters/TripWireHook.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTripWireHookProperties = TripwireHookStates;
}

JavaTripWireHookProperties JavaTripWireHookProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .attached = getProp(props, "attached"),
        .facing = getProp(props, "facing"),
        .powered = getProp(props, "powered"),
    };
}

BedrockBlock TripWireHookTypeConverter::convertTyped(const std::string& id, const JavaTripWireHookProperties& properties) const {
    BedrockTripWireHookProperties state{};
    state.attached_bit = (properties.attached == "true");
    state.powered_bit = (properties.powered == "true");
    if (properties.facing == "south") {
        state.direction = 0;
    } else if (properties.facing == "west") {
        state.direction = 1;
    } else if (properties.facing == "north") {
        state.direction = 2;
    } else if (properties.facing == "east") {
        state.direction = 3;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock TripWireHookTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTripWireHookProperties::fromMap(properties));
}
