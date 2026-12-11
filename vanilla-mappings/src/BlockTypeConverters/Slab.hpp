#pragma once

#include <stdexcept>
#include <string>
#include <unordered_map>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

inline const std::unordered_map<std::string, std::string>& getDoubleSlabsMap() {
    static const std::unordered_map<std::string, std::string> kMap = {
        {"minecraft:acacia_slab", "minecraft:acacia_double_slab"},
        {"minecraft:andesite_slab", "minecraft:andesite_double_slab"},
        {"minecraft:bamboo_slab", "minecraft:bamboo_double_slab"},
        {"minecraft:bamboo_mosaic_slab", "minecraft:bamboo_mosaic_double_slab"},
        {"minecraft:birch_slab", "minecraft:birch_double_slab"},
        {"minecraft:black_concrete_slab", "minecraft:black_concrete_double_slab"},
        {"minecraft:black_wool_slab", "minecraft:black_wool_double_slab"},
        {"minecraft:blackstone_slab", "minecraft:blackstone_double_slab"},
        {"minecraft:blue_concrete_slab", "minecraft:blue_concrete_double_slab"},
        {"minecraft:blue_wool_slab", "minecraft:blue_wool_double_slab"},
        {"minecraft:brick_slab", "minecraft:brick_double_slab"},
        {"minecraft:brown_concrete_slab", "minecraft:brown_concrete_double_slab"},
        {"minecraft:brown_wool_slab", "minecraft:brown_wool_double_slab"},
        {"minecraft:calcite_slab", "minecraft:calcite_double_slab"},
        {"minecraft:cherry_slab", "minecraft:cherry_double_slab"},
        {"minecraft:cinnabar_brick_slab", "minecraft:cinnabar_brick_double_slab"},
        {"minecraft:cinnabar_slab", "minecraft:cinnabar_double_slab"},
        {"minecraft:cobbled_deepslate_slab", "minecraft:cobbled_deepslate_double_slab"},
        {"minecraft:cobblestone_slab", "minecraft:cobblestone_double_slab"},
        {"minecraft:crimson_slab", "minecraft:crimson_double_slab"},
        {"minecraft:cut_copper_slab", "minecraft:double_cut_copper_slab"},
        {"minecraft:cut_red_sandstone_slab", "minecraft:cut_red_sandstone_double_slab"},
        {"minecraft:cut_sandstone_slab", "minecraft:cut_sandstone_double_slab"},
        {"minecraft:cyan_concrete_slab", "minecraft:cyan_concrete_double_slab"},
        {"minecraft:cyan_wool_slab", "minecraft:cyan_wool_double_slab"},
        {"minecraft:dark_oak_slab", "minecraft:dark_oak_double_slab"},
        {"minecraft:dark_prismarine_slab", "minecraft:dark_prismarine_double_slab"},
        {"minecraft:deepslate_brick_slab", "minecraft:deepslate_brick_double_slab"},
        {"minecraft:deepslate_tile_slab", "minecraft:deepslate_tile_double_slab"},
        {"minecraft:diorite_slab", "minecraft:diorite_double_slab"},
        {"minecraft:end_stone_brick_slab", "minecraft:end_stone_brick_double_slab"},
        {"minecraft:exposed_cut_copper_slab", "minecraft:exposed_double_cut_copper_slab"},
        {"minecraft:granite_slab", "minecraft:granite_double_slab"},
        {"minecraft:gray_concrete_slab", "minecraft:gray_concrete_double_slab"},
        {"minecraft:gray_wool_slab", "minecraft:gray_wool_double_slab"},
        {"minecraft:green_concrete_slab", "minecraft:green_concrete_double_slab"},
        {"minecraft:green_wool_slab", "minecraft:green_wool_double_slab"},
        {"minecraft:jungle_slab", "minecraft:jungle_double_slab"},
        {"minecraft:light_blue_concrete_slab", "minecraft:light_blue_concrete_double_slab"},
        {"minecraft:light_blue_wool_slab", "minecraft:light_blue_wool_double_slab"},
        {"minecraft:light_gray_concrete_slab", "minecraft:light_gray_concrete_double_slab"},
        {"minecraft:light_gray_wool_slab", "minecraft:light_gray_wool_double_slab"},
        {"minecraft:lime_concrete_slab", "minecraft:lime_concrete_double_slab"},
        {"minecraft:lime_wool_slab", "minecraft:lime_wool_double_slab"},
        {"minecraft:magenta_concrete_slab", "minecraft:magenta_concrete_double_slab"},
        {"minecraft:magenta_wool_slab", "minecraft:magenta_wool_double_slab"},
        {"minecraft:mangrove_slab", "minecraft:mangrove_double_slab"},
        {"minecraft:mossy_cobblestone_slab", "minecraft:mossy_cobblestone_double_slab"},
        {"minecraft:mossy_stone_brick_slab", "minecraft:mossy_stone_brick_double_slab"},
        {"minecraft:mud_brick_slab", "minecraft:mud_brick_double_slab"},
        {"minecraft:nether_brick_slab", "minecraft:nether_brick_double_slab"},
        {"minecraft:normal_stone_slab", "minecraft:normal_stone_double_slab"},
        {"minecraft:oak_slab", "minecraft:oak_double_slab"},
        {"minecraft:orange_concrete_slab", "minecraft:orange_concrete_double_slab"},
        {"minecraft:orange_wool_slab", "minecraft:orange_wool_double_slab"},
        {"minecraft:oxidized_cut_copper_slab", "minecraft:oxidized_double_cut_copper_slab"},
        {"minecraft:packed_ice_brick_slab", "minecraft:packed_ice_brick_double_slab"},
        {"minecraft:pale_oak_slab", "minecraft:pale_oak_double_slab"},
        {"minecraft:petrified_oak_slab", "minecraft:petrified_oak_double_slab"},
        {"minecraft:pink_concrete_slab", "minecraft:pink_concrete_double_slab"},
        {"minecraft:pink_wool_slab", "minecraft:pink_wool_double_slab"},
        {"minecraft:polished_andesite_slab", "minecraft:polished_andesite_double_slab"},
        {"minecraft:polished_blackstone_brick_slab", "minecraft:polished_blackstone_brick_double_slab"},
        {"minecraft:polished_blackstone_slab", "minecraft:polished_blackstone_double_slab"},
        {"minecraft:polished_calcite_brick_slab", "minecraft:polished_calcite_brick_double_slab"},
        {"minecraft:polished_calcite_slab", "minecraft:polished_calcite_double_slab"},
        {"minecraft:polished_cinnabar_slab", "minecraft:polished_cinnabar_double_slab"},
        {"minecraft:polished_deepslate_slab", "minecraft:polished_deepslate_double_slab"},
        {"minecraft:polished_diorite_slab", "minecraft:polished_diorite_double_slab"},
        {"minecraft:polished_granite_slab", "minecraft:polished_granite_double_slab"},
        {"minecraft:polished_sulfur_slab", "minecraft:polished_sulfur_double_slab"},
        {"minecraft:polished_tuff_slab", "minecraft:polished_tuff_double_slab"},
        {"minecraft:poplar_slab", "minecraft:poplar_double_slab"},
        {"minecraft:prismarine_brick_slab", "minecraft:prismarine_brick_double_slab"},
        {"minecraft:prismarine_slab", "minecraft:prismarine_double_slab"},
        {"minecraft:purple_concrete_slab", "minecraft:purple_concrete_double_slab"},
        {"minecraft:purple_wool_slab", "minecraft:purple_wool_double_slab"},
        {"minecraft:purpur_slab", "minecraft:purpur_double_slab"},
        {"minecraft:quartz_slab", "minecraft:quartz_double_slab"},
        {"minecraft:red_concrete_slab", "minecraft:red_concrete_double_slab"},
        {"minecraft:red_nether_brick_slab", "minecraft:red_nether_brick_double_slab"},
        {"minecraft:red_sandstone_slab", "minecraft:red_sandstone_double_slab"},
        {"minecraft:red_wool_slab", "minecraft:red_wool_double_slab"},
        {"minecraft:resin_brick_slab", "minecraft:resin_brick_double_slab"},
        {"minecraft:sandstone_slab", "minecraft:sandstone_double_slab"},
        {"minecraft:smooth_quartz_slab", "minecraft:smooth_quartz_double_slab"},
        {"minecraft:smooth_red_sandstone_slab", "minecraft:smooth_red_sandstone_double_slab"},
        {"minecraft:smooth_sandstone_slab", "minecraft:smooth_sandstone_double_slab"},
        {"minecraft:smooth_stone_slab", "minecraft:smooth_stone_double_slab"},
        {"minecraft:snow_brick_slab", "minecraft:snow_brick_double_slab"},
        {"minecraft:spruce_slab", "minecraft:spruce_double_slab"},
        {"minecraft:stone_brick_slab", "minecraft:stone_brick_double_slab"},
        {"minecraft:stone_slab", "minecraft:normal_stone_double_slab"},
        {"minecraft:sulfur_brick_slab", "minecraft:sulfur_brick_double_slab"},
        {"minecraft:sulfur_slab", "minecraft:sulfur_double_slab"},
        {"minecraft:tuff_brick_slab", "minecraft:tuff_brick_double_slab"},
        {"minecraft:tuff_slab", "minecraft:tuff_double_slab"},
        {"minecraft:warped_slab", "minecraft:warped_double_slab"},
        {"minecraft:waxed_cut_copper_slab", "minecraft:waxed_double_cut_copper_slab"},
        {"minecraft:waxed_exposed_cut_copper_slab", "minecraft:waxed_exposed_double_cut_copper_slab"},
        {"minecraft:waxed_oxidized_cut_copper_slab", "minecraft:waxed_oxidized_double_cut_copper_slab"},
        {"minecraft:waxed_weathered_cut_copper_slab", "minecraft:waxed_weathered_double_cut_copper_slab"},
        {"minecraft:weathered_cut_copper_slab", "minecraft:weathered_double_cut_copper_slab"},
        {"minecraft:white_concrete_slab", "minecraft:white_concrete_double_slab"},
        {"minecraft:white_wool_slab", "minecraft:white_wool_double_slab"},
        {"minecraft:yellow_concrete_slab", "minecraft:yellow_concrete_double_slab"},
        {"minecraft:yellow_wool_slab", "minecraft:yellow_wool_double_slab"},
    };
    return kMap;
}

struct JavaSlabProperties {
    std::string type;
    std::string waterlogged;

    static JavaSlabProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "type", "bottom"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockSlabProperties = OakSlabStates;
using BedrockDoubleSlabProperties = OakDoubleSlabStates;
using BedrockWeatheringCopperSlabProperties = CutCopperSlabStates;
using BedrockDoubleWeatheringCopperSlabProperties = DoubleCutCopperSlabStates;

class SlabTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSlabProperties& properties) const {
        if (properties.type == "double") {
            const auto& map = getDoubleSlabsMap();
            const auto it = map.find(id);
            if (it == map.end()) {
                throw std::runtime_error("Failed to get bedrock id for block " + id + " in double slabs type mapping");
            }
            BedrockDoubleSlabProperties states{};
            states.minecraft_vertical_half = "bottom";
            return toBedrockBlock(it->second, states);
        }

        BedrockSlabProperties states{};
        states.minecraft_vertical_half = (properties.type == "top") ? "top" : "bottom";
        if (id == "minecraft:stone_slab") {
            return toBedrockBlock("minecraft:normal_stone_slab", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSlabProperties::fromMap(properties));
    }
};
