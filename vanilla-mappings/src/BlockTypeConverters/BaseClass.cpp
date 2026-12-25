#include "BlockTypeConverters/BaseClass.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include "Data/MinecraftBlocks.h"
#include "Data/VanillaData.h"

const std::unordered_map<std::string, std::string>& getBlockIdsMap() {
    static const std::unordered_map<std::string, std::string> kBlockIdsMap = {
        {"minecraft:cave_air", "minecraft:air"},
        {"minecraft:void_air", "minecraft:air"},
        {"minecraft:bricks", "minecraft:brick_block"},
        {"minecraft:nether_bricks", "minecraft:nether_brick"},
        {"minecraft:red_nether_bricks", "minecraft:red_nether_brick"},
        {"minecraft:note_block", "minecraft:noteblock"},
        {"minecraft:cobweb", "minecraft:web"},
        {"minecraft:dead_bush", "minecraft:deadbush"},
        {"minecraft:dirt_path", "minecraft:grass_path"},
        {"minecraft:end_stone_bricks", "minecraft:end_bricks"},
        {"minecraft:stonecutter", "minecraft:stonecutter_block"},
        {"minecraft:frogspawn", "minecraft:frog_spawn"},
        {"minecraft:kelp_plant", "minecraft:kelp"},
        {"minecraft:lily_pad", "minecraft:waterlily"},
        {"minecraft:magma_block", "minecraft:magma"},
        {"minecraft:melon", "minecraft:melon_block"},
        {"minecraft:nether_quartz_ore", "minecraft:quartz_ore"},
        {"minecraft:rooted_dirt", "minecraft:dirt_with_roots"},
        {"minecraft:shulker_box", "minecraft:undyed_shulker_box"},
        {"minecraft:slime_block", "minecraft:slime"},
        {"minecraft:snow_block", "minecraft:snow"},
        {"minecraft:spawner", "minecraft:mob_spawner"},
        {"minecraft:waxed_copper_block", "minecraft:waxed_copper"},
        {"minecraft:terracotta", "minecraft:hardened_clay"},
        {"minecraft:moving_piston", "minecraft:moving_block"},
        {"minecraft:test_instance_block", "minecraft:unknown"},
    };
    return kBlockIdsMap;
}

const std::unordered_set<std::string>& getUnobtainableBlocks() {
    static const std::unordered_set<std::string> kUnobtainableBlocks = {
        "minecraft:glowingobsidian",
        "minecraft:info_update",
        "minecraft:info_update2",
        "minecraft:invisible_bedrock",
        "minecraft:reserved6",
        "minecraft:stonecutter",
        "minecraft:netherreactor",
        "minecraft:end_gateway",
        "minecraft:moving_block",
    };
    return kUnobtainableBlocks;
}

std::string mapBlockId(const std::string& id) {
    const auto& ids = getBlockIdsMap();
    if (auto it = ids.find(id); it != ids.end()) {
        return it->second;
    }
    return id;
}

void BlockTypeConverterBase::assertBlock(const BedrockBlock& block) {
    if (getUnobtainableBlocks().contains(block.name)) {
        return;
    }
    const auto& items = getMinecraftBlocks().bedrockBlocks.data_items;
    const std::uint64_t generation = getMinecraftBlocksGeneration();
    static std::uint64_t cachedGeneration = 0;
    static std::unordered_map<std::string_view, std::size_t> itemIndex;
    // Build a fresh map on re-init: MSVC unordered_map::clear() hashes old keys when sparse, which would read freed strings.
    if (cachedGeneration != generation) {
        std::unordered_map<std::string_view, std::size_t> nextIndex;
        nextIndex.reserve(items.size());
        for (std::size_t i = 0; i < items.size(); ++i) {
            nextIndex.emplace(items[i].name, i);
        }
        itemIndex.swap(nextIndex);
        cachedGeneration = generation;
    }

    const auto itemIt = itemIndex.find(block.name);
    if (itemIt == itemIndex.end()) {
        throw std::runtime_error("Could not find bedrock block for " + block.name);
    }
    const auto& item = items[itemIt->second];
    if (!item.properties.empty()) {
        std::string missing;
        for (const auto& prop : item.properties) {
            bool found = std::any_of(block.properties.begin(), block.properties.end(), [&](const auto& pair) {
                return pair.first == prop.name;
            });
            if (!found) {
                if (!missing.empty()) {
                    missing += ", ";
                }
                missing += prop.name;
            }
        }
        if (!missing.empty()) {
            throw std::runtime_error("Missing properties for '" + block.name + "': " + missing);
        }
    }
}

BedrockBlock EmptyBlockTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    const std::string typeId = mapBlockId(id);
    BedrockBlock block{typeId, {}};

    if (typeId == "minecraft:bedrock") {
        BedrockStates states;
        states.infiniburn_bit = false;
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:cauldron") {
        CauldronStates states;
        states.cauldron_liquid = "water";
        states.fill_level = 0;
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:chiseled_quartz_block") {
        ChiseledQuartzBlockStates states;
        states.pillar_axis = "y";
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:chorus_plant") {
        ChorusPlantStates states;
        states.minecraft_connection_down = getProp(properties, "down") == "true";
        states.minecraft_connection_east = getProp(properties, "east") == "true";
        states.minecraft_connection_north = getProp(properties, "north") == "true";
        states.minecraft_connection_south = getProp(properties, "south") == "true";
        states.minecraft_connection_up = getProp(properties, "up") == "true";
        states.minecraft_connection_west = getProp(properties, "west") == "true";
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:purpur_block") {
        PurpurBlockStates states;
        states.pillar_axis = "y";
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:quartz_block") {
        QuartzBlockStates states;
        states.pillar_axis = "y";
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:seagrass") {
        SeagrassStates states;
        states.sea_grass_type = "default";
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:smooth_quartz") {
        SmoothQuartzStates states;
        states.pillar_axis = "y";
        block = toBedrockBlock(typeId, states);
    } else if (typeId == "minecraft:soul_fire") {
        SoulFireStates states;
        states.age = 0;
        block = toBedrockBlock(typeId, states);
    }

    assertBlock(block);
    return block;
}
