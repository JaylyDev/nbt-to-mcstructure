#include "BlockTypeConverters/Chest.h"

#include "Data/VanillaData.h"

namespace {
using BedrockChestProperties = ChestStates;
}

JavaChestProperties JavaChestProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "type", "single"),
        getProp(props, "facing", "south"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock ChestTypeConverter::convertTyped(const std::string& id, const JavaChestProperties& properties) const {
    BedrockChestProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock ChestTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaChestProperties::fromMap(properties));
}
