#include "BlockTypeConverters/Repeater.h"

#include "Data/VanillaData.h"

using BedrockRepeaterProperties = PoweredRepeaterStates;

JavaRepeaterProperties JavaRepeaterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "delay"),
        getProp(props, "facing"),
        getProp(props, "locked"),
        getProp(props, "powered"),
    };
}

BedrockBlock RepeaterTypeConverter::convertTyped(const std::string& /*id*/, const JavaRepeaterProperties& properties) const {
    BedrockRepeaterProperties state{};
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    const int delayVal = properties.delay.empty() ? 1 : parseIntRange<1, 4>(properties.delay).value();
    state.repeater_delay = IntRange<0, 3>::fromRuntime(delayVal - 1);
    state.locked = (properties.locked == "true");
    return toBedrockBlock(
        (properties.powered == "true") ? "minecraft:powered_repeater" : "minecraft:unpowered_repeater",
        state
    );
}

BedrockBlock RepeaterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRepeaterProperties::fromMap(properties));
}
