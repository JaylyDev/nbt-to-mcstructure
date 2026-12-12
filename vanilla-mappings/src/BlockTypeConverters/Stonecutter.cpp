#include "BlockTypeConverters/Stonecutter.h"

#include "Data/VanillaData.h"

using BedrockStonecutterProperties = StonecutterBlockStates;

JavaStonecutterProperties JavaStonecutterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
    };
}

BedrockBlock StonecutterTypeConverter::convertTyped(const std::string& /*id*/, const JavaStonecutterProperties& properties) const {
    BedrockStonecutterProperties state{};
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock("minecraft:stonecutter_block", state);
}

BedrockBlock StonecutterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaStonecutterProperties::fromMap(properties));
}
