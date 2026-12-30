#include "BlockTypeConverters/TripWireHook.h"
#include "BlockStateConverters/Direction.h"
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
    state.direction = DirectionStateConverter::fromSouthWestNorthEast(properties.facing);
    return toBedrockBlock(id, state);
}

BedrockBlock TripWireHookTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTripWireHookProperties::fromMap(properties));
}
