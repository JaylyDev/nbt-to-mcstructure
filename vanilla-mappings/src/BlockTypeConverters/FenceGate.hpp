#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaFenceGateProperties {
    std::string facing;
    std::string in_wall;
    std::string open;
    std::string powered;

    static JavaFenceGateProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "in_wall"),
            getProp(props, "open"),
            getProp(props, "powered"),
        };
    }
};

using BedrockFenceGateProperties = FenceGateStates;

class FenceGateTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFenceGateProperties& properties) const {
        BedrockFenceGateProperties states{};
        states.minecraft_cardinal_direction = "south";
        states.in_wall_bit = false;
        states.open_bit = false;

        if (properties.facing == "north" || properties.facing == "west" || properties.facing == "east") {
            states.minecraft_cardinal_direction = properties.facing;
        }
        if (properties.in_wall == "true") {
            states.in_wall_bit = true;
        }
        if (properties.open == "true") {
            states.open_bit = true;
        }

        if (id == "minecraft:oak_fence_gate") {
            return toBedrockBlock("minecraft:fence_gate", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFenceGateProperties::fromMap(properties));
    }
};
