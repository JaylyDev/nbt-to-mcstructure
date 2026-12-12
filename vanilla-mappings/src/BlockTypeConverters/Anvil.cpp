#include "BlockTypeConverters/Anvil.h"

#include "Data/VanillaData.h"

namespace {
using BedrockAnvilProperties = AnvilStates;
}

JavaAnvilProperties JavaAnvilProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
    };
}

BedrockBlock AnvilTypeConverter::convertTyped(const std::string& id, const JavaAnvilProperties& properties) const {
    BedrockAnvilProperties states;
    states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock(id, states);
}

BedrockBlock AnvilTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaAnvilProperties::fromMap(properties));
}
