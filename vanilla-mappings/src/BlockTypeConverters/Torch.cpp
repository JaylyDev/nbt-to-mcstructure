#include "BlockTypeConverters/Torch.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTorchProperties = TorchStates;
}

JavaTorchProperties JavaTorchProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
        .lit = getProp(props, "lit"),
    };
}

BedrockBlock TorchTypeConverter::convertTyped(const std::string& id, const JavaTorchProperties& properties) const {
    BedrockTorchProperties states{};
    states.torch_facing_direction = "top";

    if (properties.facing == "north") {
        states.torch_facing_direction = "south";
    } else if (properties.facing == "south") {
        states.torch_facing_direction = "north";
    } else if (properties.facing == "east") {
        states.torch_facing_direction = "west";
    } else if (properties.facing == "west") {
        states.torch_facing_direction = "east";
    }

    if (id == "minecraft:torch" || id == "minecraft:wall_torch") {
        return toBedrockBlock("minecraft:torch", states);
    }
    if (id == "minecraft:soul_torch" || id == "minecraft:soul_wall_torch") {
        return toBedrockBlock("minecraft:soul_torch", states);
    }
    if (id == "minecraft:copper_torch" || id == "minecraft:copper_wall_torch") {
        return toBedrockBlock("minecraft:copper_torch", states);
    }
    if (id == "minecraft:redstone_torch" || id == "minecraft:redstone_wall_torch") {
        const std::string bedrockId = (properties.lit == "false")
            ? "minecraft:unlit_redstone_torch"
            : "minecraft:redstone_torch";
        return toBedrockBlock(bedrockId, states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock TorchTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTorchProperties::fromMap(properties));
}
