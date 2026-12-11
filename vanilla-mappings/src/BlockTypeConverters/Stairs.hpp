#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaStairsProperties {
    std::string facing;
    std::string half;
    std::string shape;
    std::string waterlogged;

    static JavaStairsProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "east"),
            getProp(props, "half", "bottom"),
            getProp(props, "shape", "straight"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockStairsProperties = OakStairsStates;

class StairsTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStairsProperties& properties) const {
        BedrockStairsProperties states{};
        states.upside_down_bit = (properties.half == "top");
        states.weirdo_direction = 0;

        if (properties.facing == "west") {
            states.weirdo_direction = 1;
        } else if (properties.facing == "north") {
            states.weirdo_direction = 3;
        } else if (properties.facing == "south") {
            states.weirdo_direction = 2;
        }

        if (properties.shape == "inner_left" || properties.shape == "inner_right" ||
            properties.shape == "outer_left" || properties.shape == "outer_right") {
            states.minecraft_corner = properties.shape;
        } else {
            states.minecraft_corner = "none";
        }

        if (id == "minecraft:cobblestone_stairs") {
            return toBedrockBlock("minecraft:stone_stairs", states);
        }
        if (id == "minecraft:prismarine_brick_stairs") {
            return toBedrockBlock("minecraft:prismarine_bricks_stairs", states);
        }
        if (id == "minecraft:end_stone_brick_stairs") {
            return toBedrockBlock("minecraft:end_brick_stairs", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaStairsProperties::fromMap(properties));
    }
};
