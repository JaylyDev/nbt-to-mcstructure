#include "BlockTypeConverters/Stairs.h"

#include "BlockStateConverters/MinecraftCorner.h"
#include "BlockStateConverters/WeirdoDirection.h"
#include "Data/VanillaData.h"

using BedrockStairsProperties = OakStairsStates;

JavaStairsProperties JavaStairsProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "east"),
        getProp(props, "half", "bottom"),
        getProp(props, "shape", "straight"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock StairsTypeConverter::convertTyped(const std::string& id, const JavaStairsProperties& properties) const {
    BedrockStairsProperties states{};
    states.upside_down_bit = (properties.half == "top");
    states.weirdo_direction = WeirdoDirectionStateConverter::fromFacing(properties.facing);
    states.minecraft_corner = MinecraftCornerStateConverter::fromShape(properties.shape);

    if (id == "minecraft:cobblestone_stairs") {
        return toBedrockBlock("minecraft:stone_stairs", states);
    }
    if (id == "minecraft:prismarine_brick_stairs") {
        return toBedrockBlock("minecraft:prismarine_bricks_stairs", states);
    }
    if (id == "minecraft:end_stone_brick_stairs") {
        return toBedrockBlock("minecraft:end_brick_stairs", states);
    }
    if (id == "minecraft:stone_stairs") {
        return toBedrockBlock("minecraft:normal_stone_stairs", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock StairsTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaStairsProperties::fromMap(properties));
}
