#include "BlockTypeConverters/Tripwire.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTripwireProperties = TripWireStates;
}

JavaTripwireProperties JavaTripwireProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .attached = getProp(props, "attached"),
        .disarmed = getProp(props, "disarmed"),
        .east = getProp(props, "east"),
        .north = getProp(props, "north"),
        .powered = getProp(props, "powered"),
        .south = getProp(props, "south"),
        .west = getProp(props, "west"),
    };
}

BedrockBlock TripwireTypeConverter::convertTyped(const std::string& id, const JavaTripwireProperties& /*properties*/) const {
    BedrockTripwireProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TripwireTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTripwireProperties::fromMap(properties));
}
