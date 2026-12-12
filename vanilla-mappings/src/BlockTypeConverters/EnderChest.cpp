#include "BlockTypeConverters/EnderChest.h"

#include "Data/VanillaData.h"

using BedrockEnderChestProperties = EnderChestStates;

JavaEnderChestProperties JavaEnderChestProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock EnderChestTypeConverter::convertTyped(const std::string& id, const JavaEnderChestProperties& properties) const {
    BedrockEnderChestProperties state{};
    if (!properties.facing.empty()) {
        state.minecraft_cardinal_direction = properties.facing;
    }

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock EnderChestTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaEnderChestProperties::fromMap(properties));
}
