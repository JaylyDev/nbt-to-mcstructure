#include "BlockTypeConverters/Furnace.h"

#include "Data/VanillaData.h"

using BedrockFurnaceProperties = FurnaceStates;

JavaFurnaceProperties JavaFurnaceProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "lit"),
    };
}

BedrockBlock FurnaceTypeConverter::convertTyped(const std::string& id, const JavaFurnaceProperties& properties) const {
    BedrockFurnaceProperties state{};
    if (!properties.facing.empty()) {
        state.minecraft_cardinal_direction = properties.facing;
    }

    if (properties.lit == "true") {
        return toBedrockBlock("minecraft:lit_furnace", state);
    }
    return toBedrockBlock(id, state);
}

BedrockBlock FurnaceTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFurnaceProperties::fromMap(properties));
}
