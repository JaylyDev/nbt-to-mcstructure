#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "BlockTypeConverters/BaseClass.hpp"
#include "BlockTypeConverters/BrittleIce.hpp"
#include "BlockTypeConverters/Cake.hpp"
#include "BlockTypeConverters/ChiseledBookShelf.hpp"
#include "BlockTypeConverters/CopperChest.hpp"
#include "BlockTypeConverters/CopperGolemStatue.hpp"
#include "BlockTypeConverters/CreakingHeart.hpp"
#include "BlockTypeConverters/Door.hpp"
#include "BlockTypeConverters/DriedGhast.hpp"
#include "BlockTypeConverters/Farmland.hpp"
#include "BlockTypeConverters/FlowerBed.hpp"
#include "BlockTypeConverters/LeafLitter.hpp"
#include "BlockTypeConverters/PotentSulfur.hpp"
#include "BlockTypeConverters/Rails.hpp"
#include "BlockTypeConverters/Shelf.hpp"
#include "BlockTypeConverters/Stairs.hpp"
#include "BlockTypeConverters/SulfurSpike.hpp"
#include "BlockTypeConverters/Trapdoor.hpp"
#include "BlockTypeConverters/WallBanner.hpp"
#include "BlockTypeConverters/WeatheringCopperTrapdoor.hpp"
#include "Data/MinecraftBlocks.hpp"
#include "Types/IntRange.hpp"

namespace {

int g_failures = 0;

void check(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
        ++g_failures;
    }
}

template <typename T>
void expectProp(const BedrockBlock& block, const std::string& key, const T& expected) {
    for (const auto& [propName, propVal] : block.properties) {
        if (propName == key) {
            const auto* typed = std::get_if<T>(&propVal);
            check(typed != nullptr && *typed == expected, block.name + " property '" + key + "' mismatch");
            return;
        }
    }
    check(false, block.name + " missing property '" + key + "'");
}

template <typename Exception, typename Fn>
void expectThrows(Fn&& fn, const std::string& message) {
    try {
        fn();
        check(false, message + " (did not throw)");
    } catch (const Exception&) {
    }
}

void testIntRange() {
    constexpr IntRange<0, 9> zero = 0;
    constexpr IntRange<0, 9> nine = 9;
    constexpr IntRange<0, 9> def;
    constexpr IntRange<1, 5> narrow = 3;
    constexpr IntRange<0, 9> widened = narrow;

    static_assert(zero.value() == 0);
    static_assert(nine.value() == 9);
    static_assert(def.value() == 0);
    static_assert(widened.value() == 3);

    IntRange<0, 9> assigned = 0;
    assigned = 9;
    check(assigned.value() == 9, "IntRange assignment");

    check(IntRange<0, 9>::fromRuntime(0).value() == 0, "IntRange::fromRuntime(0)");
    check(IntRange<0, 9>::fromRuntime(9).value() == 9, "IntRange::fromRuntime(9)");
    expectThrows<std::out_of_range>([] { (void)IntRange<0, 9>::fromRuntime(-1); }, "fromRuntime(-1)");
    expectThrows<std::out_of_range>([] { (void)IntRange<0, 9>::fromRuntime(10); }, "fromRuntime(10)");

    check(parseIntRange<0, 9>("5").value() == 5, "parseIntRange(\"5\")");
    expectThrows<std::out_of_range>([] { (void)parseIntRange<0, 9>("10"); }, "parseIntRange(\"10\")");
}

void testPortedConverters() {
    const RailTypeConverter rail;
    const std::vector<std::pair<std::string, int>> railShapes = {
        {"north_south", 0},
        {"east_west", 1},
        {"ascending_east", 2},
        {"ascending_west", 3},
        {"ascending_north", 4},
        {"ascending_south", 5},
        {"south_east", 6},
        {"south_west", 7},
        {"north_west", 8},
        {"north_east", 9},
    };
    for (const auto& [shape, expectedDir] : railShapes) {
        const BedrockBlock block = rail.convert("minecraft:rail", {{"shape", shape}});
        check(block.name == "minecraft:rail", "rail name");
        expectProp<int>(block, "rail_direction", expectedDir);
    }
    const BedrockBlock poweredRail = rail.convert("minecraft:powered_rail", {{"shape", "east_west"}, {"powered", "true"}});
    check(poweredRail.name == "minecraft:golden_rail", "powered_rail -> golden_rail");
    expectProp<int>(poweredRail, "rail_direction", 1);
    expectProp<bool>(poweredRail, "rail_data_bit", true);

    const StairsTypeConverter stairs;
    const BedrockBlock cornerStairs = stairs.convert(
        "minecraft:oak_stairs",
        {{"facing", "north"}, {"half", "top"}, {"shape", "inner_left"}}
    );
    expectProp<std::string>(cornerStairs, "minecraft:corner", "inner_left");
    expectProp<bool>(cornerStairs, "upside_down_bit", true);
    expectProp<int>(cornerStairs, "weirdo_direction", 3);
    const BedrockBlock straightStairs = stairs.convert("minecraft:cobblestone_stairs", {{"shape", "straight"}});
    check(straightStairs.name == "minecraft:stone_stairs", "cobblestone_stairs -> stone_stairs");
    expectProp<std::string>(straightStairs, "minecraft:corner", "none");

    const DoorTypeConverter door;
    const BedrockBlock oakDoor = door.convert(
        "minecraft:oak_door",
        {{"facing", "north"}, {"half", "upper"}, {"hinge", "right"}, {"open", "true"}}
    );
    check(oakDoor.name == "minecraft:wooden_door", "oak_door -> wooden_door");
    expectProp<std::string>(oakDoor, "minecraft:cardinal_direction", "east");
    expectProp<bool>(oakDoor, "door_hinge_bit", true);
    expectProp<bool>(oakDoor, "open_bit", true);
    expectProp<bool>(oakDoor, "upper_block_bit", true);

    const CakeTypeConverter cake;
    const BedrockBlock cakeBlock = cake.convert("minecraft:cake", {{"bites", "4"}});
    expectProp<int>(cakeBlock, "bite_counter", 4);
    expectThrows<std::out_of_range>([&] { (void)cake.convert("minecraft:cake", {{"bites", "7"}}); }, "cake bites=7");

    const ChiseledBookShelfTypeConverter shelf;
    const BedrockBlock shelfBlock = shelf.convert(
        "minecraft:chiseled_bookshelf",
        {{"facing", "north"}, {"slot_0_occupied", "true"}, {"slot_2_occupied", "true"}, {"slot_5_occupied", "true"}}
    );
    expectProp<int>(shelfBlock, "direction", 2);
    expectProp<int>(shelfBlock, "books_stored", 37);

    const CreakingHeartTypeConverter creakingHeart;
    const BedrockBlock heartBlock = creakingHeart.convert(
        "minecraft:creaking_heart",
        {{"axis", "x"}, {"creaking_heart_state", "awake"}, {"natural", "true"}}
    );
    expectProp<std::string>(heartBlock, "creaking_heart_state", "awake");
    expectProp<bool>(heartBlock, "natural", true);
    expectProp<std::string>(heartBlock, "pillar_axis", "x");

    const EmptyBlockTypeConverter empty;
    const BedrockBlock bedrock = empty.convert("minecraft:bedrock", {});
    check(bedrock.name == "minecraft:bedrock", "empty bedrock");
    expectProp<bool>(bedrock, "infiniburn_bit", false);

    const BedrockBlock cauldron = empty.convert("minecraft:cauldron", {});
    check(cauldron.name == "minecraft:cauldron", "empty cauldron");
    expectProp<std::string>(cauldron, "cauldron_liquid", "water");
    expectProp<int>(cauldron, "fill_level", 0);

    const BedrockBlock chorus = empty.convert("minecraft:chorus_plant", {{"north", "true"}, {"up", "true"}});
    check(chorus.name == "minecraft:chorus_plant", "empty chorus_plant");
    expectProp<bool>(chorus, "minecraft:connection_north", true);
    expectProp<bool>(chorus, "minecraft:connection_up", true);
    expectProp<bool>(chorus, "minecraft:connection_south", false);

    const TrapdoorTypeConverter oakTrapdoor;
    const BedrockBlock oakTrap = oakTrapdoor.convert(
        "minecraft:oak_trapdoor",
        {{"facing", "north"}, {"half", "top"}, {"open", "true"}}
    );
    check(oakTrap.name == "minecraft:trapdoor", "oak_trapdoor -> trapdoor");
    expectProp<int>(oakTrap, "direction", 3);
    expectProp<bool>(oakTrap, "upside_down_bit", true);
    expectProp<bool>(oakTrap, "open_bit", true);

    const WallBannerTypeConverter wallBanner;
    const BedrockBlock redBanner = wallBanner.convert("minecraft:red_wall_banner", {{"facing", "north"}});
    check(redBanner.name == "minecraft:wall_banner", "red_wall_banner -> wall_banner");
    expectProp<int>(redBanner, "facing_direction", 2);

    const BedrockBlock soulFire = empty.convert("minecraft:soul_fire", {});
    check(soulFire.name == "minecraft:soul_fire", "empty soul_fire");
    expectProp<int>(soulFire, "age", 0);
}

void testJava264Converters() {
    const DriedGhastTypeConverter driedGhast;
    const BedrockBlock ghast = driedGhast.convert("minecraft:dried_ghast", {{"facing", "east"}, {"hydration", "2"}});
    expectProp<std::string>(ghast, "minecraft:cardinal_direction", "east");
    expectProp<int>(ghast, "rehydration_level", 2);

    const CopperChestTypeConverter copperChest;
    const BedrockBlock chest = copperChest.convert("minecraft:copper_chest", {{"facing", "west"}});
    expectProp<std::string>(chest, "minecraft:cardinal_direction", "west");

    const CopperGolemStatueTypeConverter statue;
    const BedrockBlock statueBlock = statue.convert("minecraft:copper_golem_statue", {{"facing", "north"}});
    expectProp<std::string>(statueBlock, "minecraft:cardinal_direction", "north");

    const ShelfTypeConverter shelf;
    const BedrockBlock shelfBlock = shelf.convert(
        "minecraft:acacia_shelf",
        {{"facing", "east"}, {"powered", "true"}, {"side_chain", "center"}}
    );
    expectProp<std::string>(shelfBlock, "minecraft:cardinal_direction", "east");
    expectProp<bool>(shelfBlock, "powered_bit", true);
    expectProp<int>(shelfBlock, "powered_shelf_type", 2);

    const LeafLitterTypeConverter leafLitter;
    const BedrockBlock litter = leafLitter.convert("minecraft:leaf_litter", {{"facing", "west"}, {"segment_amount", "4"}});
    expectProp<std::string>(litter, "minecraft:cardinal_direction", "west");
    expectProp<int>(litter, "growth", 3);

    const BrittleIceTypeConverter brittleIce;
    const BedrockBlock ice = brittleIce.convert("minecraft:brittle_ice", {{"age", "12"}});
    expectProp<int>(ice, "age", 12);

    const FarmlandTypeConverter farmland;
    const BedrockBlock farm = farmland.convert("minecraft:farmland", {{"moisture", "7"}});
    expectProp<int>(farm, "moisturized_amount", 7);

    const FlowerBedTypeConverter flowerBed;
    const BedrockBlock petals = flowerBed.convert("minecraft:pink_petals", {{"facing", "north"}, {"flower_amount", "3"}});
    expectProp<std::string>(petals, "minecraft:cardinal_direction", "north");
    expectProp<int>(petals, "growth", 2);

    const WeatheringCopperTrapdoorTypeConverter trapdoor;
    const BedrockBlock trap = trapdoor.convert(
        "minecraft:copper_trapdoor",
        {{"facing", "east"}, {"half", "top"}, {"open", "true"}}
    );
    expectProp<int>(trap, "direction", 0);
    expectProp<bool>(trap, "upside_down_bit", true);
    expectProp<bool>(trap, "open_bit", true);

    const PotentSulfurTypeConverter potentSulfur;
    const BedrockBlock sulfur = potentSulfur.convert("minecraft:potent_sulfur", {{"potent_sulfur_state", "dormant"}});
    expectProp<std::string>(sulfur, "potent_sulfur_state", "dormant");

    const SulfurSpikeTypeConverter sulfurSpike;
    const BedrockBlock spike = sulfurSpike.convert(
        "minecraft:sulfur_spike",
        {{"thickness", "tip_merge"}, {"vertical_direction", "down"}}
    );
    expectProp<std::string>(spike, "dripstone_thickness", "merge");
    expectProp<bool>(spike, "hanging", true);
}

}  // namespace

int main() {
    initMinecraftBlocks();
    testIntRange();
    testPortedConverters();
    testJava264Converters();

    if (g_failures > 0) {
        std::cerr << g_failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "All vanilla-mappings unit tests passed\n";
    return 0;
}
