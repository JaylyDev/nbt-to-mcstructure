#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTorchProperties {
    std::string facing;
    std::string lit;

    static JavaTorchProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
            .lit = getProp(props, "lit"),
        };
    }
};

using BedrockTorchProperties = TorchStates;

class TorchTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTorchProperties& properties) const {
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

        if (properties.lit == "false" && id == "minecraft:redstone_wall_torch") {
            return toBedrockBlock("minecraft:unlit_redstone_torch", states);
        }
        return toBedrockBlock("minecraft:redstone_torch", states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTorchProperties::fromMap(properties));
    }
};
