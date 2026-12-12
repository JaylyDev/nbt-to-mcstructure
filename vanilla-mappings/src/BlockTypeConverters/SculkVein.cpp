#include "BlockTypeConverters/SculkVein.h"

#include "Data/VanillaData.h"

using BedrockSculkVeinProperties = SculkVeinStates;

JavaSculkVeinProperties JavaSculkVeinProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "down"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "up"),
        getProp(props, "waterlogged"),
        getProp(props, "west"),
    };
}

BedrockBlock SculkVeinTypeConverter::convertTyped(const std::string& id, const JavaSculkVeinProperties& /*properties*/) const {
    BedrockSculkVeinProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock SculkVeinTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSculkVeinProperties::fromMap(properties));
}
