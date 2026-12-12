#include "BlockTypeConverters/CopperChest.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCopperChestProperties = CopperChestStates;
}

JavaCopperChestProperties JavaCopperChestProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "type", "single"),
        getProp(props, "facing", "south"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CopperChestTypeConverter::convertTyped(const std::string& id, const JavaCopperChestProperties& properties) const {
    BedrockCopperChestProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock(id, state);
}

BedrockBlock CopperChestTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCopperChestProperties::fromMap(properties));
}
