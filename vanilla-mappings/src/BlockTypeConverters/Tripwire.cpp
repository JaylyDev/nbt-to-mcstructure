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

BedrockBlock TripwireTypeConverter::convertTyped(const std::string& /*id*/, const JavaTripwireProperties& properties) const {
    BedrockTripwireProperties state{};
    state.attached_bit = (properties.attached == "true");
    state.disarmed_bit = (properties.disarmed == "true");
    state.powered_bit = (properties.powered == "true");
    state.suspended_bit = true;
    state.minecraft_connection_east = (properties.east == "true");
    state.minecraft_connection_north = (properties.north == "true");
    state.minecraft_connection_south = (properties.south == "true");
    state.minecraft_connection_west = (properties.west == "true");
    return toBedrockBlock("minecraft:trip_wire", state);
}

BedrockBlock TripwireTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTripwireProperties::fromMap(properties));
}
