#include "BlockTypeConverters/BlastFurnace.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBlastFurnaceProperties = BlastFurnaceStates;
}

JavaBlastFurnaceProperties JavaBlastFurnaceProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "lit", "false"),
    };
}

BedrockBlock BlastFurnaceTypeConverter::convertTyped(const std::string& id, const JavaBlastFurnaceProperties& properties) const {
    BedrockBlastFurnaceProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    if (properties.lit == "true") {
        return toBedrockBlock("minecraft:lit_blast_furnace", state);
    }
    return toBedrockBlock(id, state);
}

BedrockBlock BlastFurnaceTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBlastFurnaceProperties::fromMap(properties));
}
