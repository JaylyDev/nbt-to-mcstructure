#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "BlockStateConverters/CrackedState.h"
#include "BlockStateConverters/Direction.h"
#include "BlockStateConverters/DripstoneThickness.h"
#include "BlockStateConverters/FacingDirection.h"
#include "BlockStateConverters/MinecraftCorner.h"
#include "BlockStateConverters/MultiFaceDirectionBits.h"
#include "BlockStateConverters/SculkSensorPhase.h"
#include "BlockStateConverters/WeirdoDirection.h"
#include "BlockTypeConverters/AttachedStem.h"
#include "BlockTypeConverters/Bamboo.h"
#include "BlockTypeConverters/BaseClass.h"
#include "BlockTypeConverters/Beetroot.h"
#include "BlockTypeConverters/BlastFurnace.h"
#include "BlockTypeConverters/BrittleIce.h"
#include "BlockTypeConverters/Cake.h"
#include "BlockTypeConverters/CaveVinesPlant.h"
#include "BlockTypeConverters/ChiseledBookShelf.h"
#include "BlockTypeConverters/Comparator.h"
#include "BlockTypeConverters/CopperChest.h"
#include "BlockTypeConverters/CopperGolemStatue.h"
#include "BlockTypeConverters/CreakingHeart.h"
#include "BlockTypeConverters/DecoratedPot.h"
#include "BlockTypeConverters/Door.h"
#include "BlockTypeConverters/DriedGhast.h"
#include "BlockTypeConverters/Dropper.h"
#include "BlockTypeConverters/EndRod.h"
#include "BlockTypeConverters/Farmland.h"
#include "BlockTypeConverters/FlowerBed.h"
#include "BlockTypeConverters/Furnace.h"
#include "BlockTypeConverters/HugeMushroom.h"
#include "BlockTypeConverters/InfestedRotatedPillar.h"
#include "BlockTypeConverters/Jigsaw.h"
#include "BlockTypeConverters/Ladder.h"
#include "BlockTypeConverters/Lantern.h"
#include "BlockTypeConverters/LeafLitter.h"
#include "BlockTypeConverters/Lectern.h"
#include "BlockTypeConverters/Lever.h"
#include "BlockTypeConverters/Light.h"
#include "BlockTypeConverters/LightningRod.h"
#include "BlockTypeConverters/Liquid.h"
#include "BlockTypeConverters/Loom.h"
#include "BlockTypeConverters/MangroveLeaves.h"
#include "BlockTypeConverters/MangrovePropagule.h"
#include "BlockTypeConverters/MossyCarpet.h"
#include "BlockTypeConverters/Multiface.h"
#include "BlockTypeConverters/NetherPortal.h"
#include "BlockTypeConverters/NetherWart.h"
#include "BlockTypeConverters/Observer.h"
#include "BlockTypeConverters/Pistons.h"
#include "BlockTypeConverters/PitcherCrop.h"
#include "BlockTypeConverters/PointedDripstone.h"
#include "BlockTypeConverters/Potato.h"
#include "BlockTypeConverters/PotentSulfur.h"
#include "BlockTypeConverters/Rails.h"
#include "BlockTypeConverters/RedstoneLamp.h"
#include "BlockTypeConverters/RedstoneOre.h"
#include "BlockTypeConverters/RedstoneTorch.h"
#include "BlockTypeConverters/Repeater.h"
#include "BlockTypeConverters/RespawnAnchor.h"
#include "BlockTypeConverters/Scaffolding.h"
#include "BlockTypeConverters/SculkCatalyst.h"
#include "BlockTypeConverters/SculkSensor.h"
#include "BlockTypeConverters/SculkShrieker.h"
#include "BlockTypeConverters/SculkVein.h"
#include "BlockTypeConverters/SeaPickle.h"
#include "BlockTypeConverters/Shelf.h"
#include "BlockTypeConverters/SmallDripleaf.h"
#include "BlockTypeConverters/Smoker.h"
#include "BlockTypeConverters/SnifferEgg.h"
#include "BlockTypeConverters/SnowLayer.h"
#include "BlockTypeConverters/Stairs.h"
#include "BlockTypeConverters/Stem.h"
#include "BlockTypeConverters/Stonecutter.h"
#include "BlockTypeConverters/Structure.h"
#include "BlockTypeConverters/SugarCane.h"
#include "BlockTypeConverters/SulfurSpike.h"
#include "BlockTypeConverters/SweetBerryBush.h"
#include "BlockTypeConverters/TallFlower.h"
#include "BlockTypeConverters/TallSeagrass.h"
#include "BlockTypeConverters/TestBlock.h"
#include "BlockTypeConverters/Tnt.h"
#include "BlockTypeConverters/Torch.h"
#include "BlockTypeConverters/TorchflowerCrop.h"
#include "BlockTypeConverters/Trapdoor.h"
#include "BlockTypeConverters/TrappedChest.h"
#include "BlockTypeConverters/TrialSpawner.h"
#include "BlockTypeConverters/TripWireHook.h"
#include "BlockTypeConverters/Tripwire.h"
#include "BlockTypeConverters/TurtleEgg.h"
#include "BlockTypeConverters/Vault.h"
#include "BlockTypeConverters/Vine.h"
#include "BlockTypeConverters/WallBanner.h"
#include "BlockTypeConverters/WeatheringCopperBulb.h"
#include "BlockTypeConverters/WeatheringCopperDoor.h"
#include "BlockTypeConverters/WeatheringCopperStair.h"
#include "BlockTypeConverters/WeatheringCopperTrapDoor.h"
#include "BlockTypeConverters/WitherSkull.h"
#include <nlohmann/json.hpp>
#include "Data/MinecraftBlocks.h"
#include "Data/SchemaJson.h"
#include "Types/IntRange.h"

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

void testBlockStateConverters() {
    const std::vector<std::pair<std::string, int>> horizontal = {{"north", 2}, {"south", 3}, {"west", 4}, {"east", 5}, {"up", 0}, {"down", 0}, {"", 0}, {"bogus", 0}};
    for (const auto& [facing, expected] : horizontal) {
        check(FacingDirectionStateConverter::fromHorizontalFacing(facing).value() == expected, "FacingDirection::fromHorizontalFacing(" + facing + ")");
    }

    const std::vector<std::pair<std::string, int>> sixWay = {{"down", 0}, {"up", 1}, {"north", 2}, {"south", 3}, {"west", 4}, {"east", 5}, {"", 0}, {"bogus", 0}};
    for (const auto& [facing, expected] : sixWay) {
        check(FacingDirectionStateConverter::fromFacing(facing).value() == expected, "FacingDirection::fromFacing(" + facing + ")");
    }

    const std::vector<std::pair<std::string, int>> swne = {{"south", 0}, {"west", 1}, {"north", 2}, {"east", 3}, {"up", 0}, {"", 0}, {"bogus", 0}};
    for (const auto& [facing, expected] : swne) {
        check(DirectionStateConverter::fromSouthWestNorthEast(facing).value() == expected, "Direction::fromSouthWestNorthEast(" + facing + ")");
    }

    const std::vector<std::pair<std::string, int>> nesw = {{"north", 0}, {"east", 1}, {"south", 2}, {"west", 3}, {"up", 0}, {"", 0}, {"bogus", 0}};
    for (const auto& [facing, expected] : nesw) {
        check(DirectionStateConverter::fromNorthEastSouthWest(facing).value() == expected, "Direction::fromNorthEastSouthWest(" + facing + ")");
    }

    const std::vector<std::pair<std::string, int>> ewsn = {{"east", 0}, {"west", 1}, {"south", 2}, {"north", 3}, {"up", 0}, {"", 0}, {"bogus", 0}};
    for (const auto& [facing, expected] : ewsn) {
        check(DirectionStateConverter::fromEastWestSouthNorth(facing).value() == expected, "Direction::fromEastWestSouthNorth(" + facing + ")");
    }

    check(MultiFaceDirectionBitsStateConverter::fromFaces("false", "false", "false", "false", "false", "false").value() == 0, "MultiFace none");
    check(MultiFaceDirectionBitsStateConverter::fromFaces("true", "true", "true", "true", "true", "true").value() == 63, "MultiFace all");
    check(MultiFaceDirectionBitsStateConverter::fromFaces("true", "false", "true", "false", "true", "false").value() == 42, "MultiFace east+west+up");
    check(MultiFaceDirectionBitsStateConverter::fromFaces("", "", "", "", "", "true").value() == 1, "MultiFace down+empty");
    check(MultiFaceDirectionBitsStateConverter::fromFaces("bogus", "true", "false", "true", "false", "false").value() == 20, "MultiFace north+south+bogus");

    const std::vector<std::pair<std::string, std::string>> thicknesses = {
        {"tip_merge", "merge"},
        {"", "tip"},
        {"tip", "tip"},
        {"frustum", "frustum"},
        {"middle", "middle"},
        {"base", "base"},
    };
    for (const auto& [input, expected] : thicknesses) {
        check(DripstoneThicknessStateConverter::fromThickness(input) == expected, "DripstoneThickness::fromThickness(" + input + ")");
    }

    const std::vector<std::pair<std::string, std::string>> hatches = {
        {"0", "no_cracks"},
        {"1", "cracked"},
        {"2", "max_cracked"},
        {"", "no_cracks"},
        {"bogus", "no_cracks"},
    };
    for (const auto& [input, expected] : hatches) {
        check(CrackedStateConverter::fromHatch(input) == expected, "CrackedState::fromHatch(" + input + ")");
    }

    const std::vector<std::pair<std::string, int>> phases = {
        {"inactive", 0},
        {"active", 1},
        {"cooldown", 2},
        {"", 0},
        {"bogus", 0},
    };
    for (const auto& [input, expected] : phases) {
        check(SculkSensorPhaseStateConverter::fromPhase(input).value() == expected, "SculkSensorPhase::fromPhase(" + input + ")");
    }

    const std::vector<std::pair<std::string, int>> weirdo = {
        {"east", 0},
        {"west", 1},
        {"south", 2},
        {"north", 3},
        {"", 0},
        {"bogus", 0},
    };
    for (const auto& [input, expected] : weirdo) {
        check(WeirdoDirectionStateConverter::fromFacing(input).value() == expected, "WeirdoDirection::fromFacing(" + input + ")");
    }

    const std::vector<std::pair<std::string, std::string>> corners = {
        {"straight", "none"},
        {"inner_left", "inner_left"},
        {"inner_right", "inner_right"},
        {"outer_left", "outer_left"},
        {"outer_right", "outer_right"},
        {"", "none"},
        {"bogus", "none"},
    };
    for (const auto& [input, expected] : corners) {
        check(MinecraftCornerStateConverter::fromShape(input) == expected, "MinecraftCorner::fromShape(" + input + ")");
    }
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

void testFixedAndImplementedConverters() {
    // Block ID fixes
    const AttachedStemTypeConverter attachedStem;
    const BedrockBlock melonStemAttached = attachedStem.convert("minecraft:attached_melon_stem", {{"facing", "east"}});
    check(melonStemAttached.name == "minecraft:melon_stem", "attached_melon_stem -> melon_stem");
    expectProp<int>(melonStemAttached, "facing_direction", 5);
    expectProp<int>(melonStemAttached, "growth", 7);

    const BeetrootTypeConverter beetroot;
    const BedrockBlock beetrootBlock = beetroot.convert("minecraft:beetroots", {{"age", "2"}});
    check(beetrootBlock.name == "minecraft:beetroot", "beetroots -> beetroot");
    expectProp<int>(beetrootBlock, "growth", 4);

    const CaveVinesPlantTypeConverter caveVinesPlant;
    const BedrockBlock vinesWithBerries = caveVinesPlant.convert("minecraft:cave_vines_plant", {{"berries", "true"}});
    check(vinesWithBerries.name == "minecraft:cave_vines_body_with_berries", "cave_vines_plant berries=true");
    expectProp<int>(vinesWithBerries, "growing_plant_age", 0);
    const BedrockBlock vinesPlain = caveVinesPlant.convert("minecraft:cave_vines_plant", {{"berries", "false"}});
    check(vinesPlain.name == "minecraft:cave_vines", "cave_vines_plant berries=false");
    expectProp<int>(vinesPlain, "growing_plant_age", 0);

    const StairsTypeConverter stairs;
    const BedrockBlock stoneStairs = stairs.convert(
        "minecraft:stone_stairs",
        {{"facing", "east"}, {"half", "bottom"}, {"shape", "straight"}}
    );
    check(stoneStairs.name == "minecraft:normal_stone_stairs", "stone_stairs -> normal_stone_stairs");
    expectProp<int>(stoneStairs, "weirdo_direction", 0);
    expectProp<bool>(stoneStairs, "upside_down_bit", false);
    expectProp<std::string>(stoneStairs, "minecraft:corner", "none");

    const TestBlockTypeConverter testBlock;
    const BedrockBlock unknownTestBlock = testBlock.convert("minecraft:test_block", {{"mode", "start"}});
    check(unknownTestBlock.name == "minecraft:unknown", "test_block -> unknown");

    const EmptyBlockTypeConverter empty;
    const BedrockBlock unknownTestInstance = empty.convert("minecraft:test_instance_block", {});
    check(unknownTestInstance.name == "minecraft:unknown", "test_instance_block -> unknown");

    // Torches and lit blocks
    const TorchTypeConverter torch;
    const BedrockBlock standingTorch = torch.convert("minecraft:torch", {});
    check(standingTorch.name == "minecraft:torch", "torch name");
    expectProp<std::string>(standingTorch, "torch_facing_direction", "top");
    const BedrockBlock wallTorch = torch.convert("minecraft:wall_torch", {{"facing", "north"}});
    check(wallTorch.name == "minecraft:torch", "wall_torch -> torch");
    expectProp<std::string>(wallTorch, "torch_facing_direction", "south");
    const BedrockBlock soulTorch = torch.convert("minecraft:soul_torch", {});
    check(soulTorch.name == "minecraft:soul_torch", "soul_torch name");
    expectProp<std::string>(soulTorch, "torch_facing_direction", "top");
    const BedrockBlock copperTorch = torch.convert("minecraft:copper_torch", {});
    check(copperTorch.name == "minecraft:copper_torch", "copper_torch name");
    expectProp<std::string>(copperTorch, "torch_facing_direction", "top");
    const BedrockBlock unlitWallRedstoneTorch = torch.convert(
        "minecraft:redstone_wall_torch",
        {{"facing", "east"}, {"lit", "false"}}
    );
    check(unlitWallRedstoneTorch.name == "minecraft:unlit_redstone_torch", "redstone_wall_torch lit=false");
    expectProp<std::string>(unlitWallRedstoneTorch, "torch_facing_direction", "west");

    const RedstoneTorchTypeConverter redstoneTorch;
    const BedrockBlock litRedstoneTorch = redstoneTorch.convert("minecraft:redstone_torch", {{"lit", "true"}});
    check(litRedstoneTorch.name == "minecraft:redstone_torch", "redstone_torch lit=true");
    expectProp<std::string>(litRedstoneTorch, "torch_facing_direction", "top");
    const BedrockBlock unlitRedstoneTorch = redstoneTorch.convert("minecraft:redstone_torch", {{"lit", "false"}});
    check(unlitRedstoneTorch.name == "minecraft:unlit_redstone_torch", "redstone_torch lit=false");
    expectProp<std::string>(unlitRedstoneTorch, "torch_facing_direction", "top");

    const FurnaceTypeConverter furnace;
    const BedrockBlock litFurnace = furnace.convert("minecraft:furnace", {{"facing", "north"}, {"lit", "true"}});
    check(litFurnace.name == "minecraft:lit_furnace", "furnace lit=true");
    expectProp<std::string>(litFurnace, "minecraft:cardinal_direction", "north");
    const BedrockBlock unlitFurnace = furnace.convert("minecraft:furnace", {{"facing", "west"}, {"lit", "false"}});
    check(unlitFurnace.name == "minecraft:furnace", "furnace lit=false");
    expectProp<std::string>(unlitFurnace, "minecraft:cardinal_direction", "west");

    const BlastFurnaceTypeConverter blastFurnace;
    const BedrockBlock litBlastFurnace = blastFurnace.convert(
        "minecraft:blast_furnace",
        {{"facing", "east"}, {"lit", "true"}}
    );
    check(litBlastFurnace.name == "minecraft:lit_blast_furnace", "blast_furnace lit=true");
    expectProp<std::string>(litBlastFurnace, "minecraft:cardinal_direction", "east");
    const BedrockBlock unlitBlastFurnace = blastFurnace.convert(
        "minecraft:blast_furnace",
        {{"facing", "south"}, {"lit", "false"}}
    );
    check(unlitBlastFurnace.name == "minecraft:blast_furnace", "blast_furnace lit=false");
    expectProp<std::string>(unlitBlastFurnace, "minecraft:cardinal_direction", "south");

    const SmokerTypeConverter smoker;
    const BedrockBlock litSmoker = smoker.convert("minecraft:smoker", {{"facing", "west"}, {"lit", "true"}});
    check(litSmoker.name == "minecraft:lit_smoker", "smoker lit=true");
    expectProp<std::string>(litSmoker, "minecraft:cardinal_direction", "west");
    const BedrockBlock unlitSmoker = smoker.convert("minecraft:smoker", {{"facing", "north"}, {"lit", "false"}});
    check(unlitSmoker.name == "minecraft:smoker", "smoker lit=false");
    expectProp<std::string>(unlitSmoker, "minecraft:cardinal_direction", "north");

    const RedstoneOreTypeConverter redstoneOre;
    check(redstoneOre.convert("minecraft:redstone_ore", {{"lit", "true"}}).name == "minecraft:lit_redstone_ore",
        "redstone_ore lit=true");
    check(redstoneOre.convert("minecraft:redstone_ore", {{"lit", "false"}}).name == "minecraft:redstone_ore",
        "redstone_ore lit=false");
    check(
        redstoneOre.convert("minecraft:deepslate_redstone_ore", {{"lit", "true"}}).name ==
            "minecraft:lit_deepslate_redstone_ore",
        "deepslate_redstone_ore lit=true"
    );
    check(
        redstoneOre.convert("minecraft:deepslate_redstone_ore", {{"lit", "false"}}).name ==
            "minecraft:deepslate_redstone_ore",
        "deepslate_redstone_ore lit=false"
    );

    const RedstoneLampTypeConverter redstoneLamp;
    check(redstoneLamp.convert("minecraft:redstone_lamp", {{"lit", "true"}}).name == "minecraft:lit_redstone_lamp",
        "redstone_lamp lit=true");
    check(redstoneLamp.convert("minecraft:redstone_lamp", {{"lit", "false"}}).name == "minecraft:redstone_lamp",
        "redstone_lamp lit=false");

    const SnowLayerTypeConverter snowLayer;
    const BedrockBlock snow1 = snowLayer.convert("minecraft:snow", {{"layers", "1"}});
    check(snow1.name == "minecraft:snow_layer", "snow -> snow_layer (layers=1)");
    expectProp<bool>(snow1, "covered_bit", false);
    expectProp<int>(snow1, "height", 0);
    const BedrockBlock snow8 = snowLayer.convert("minecraft:snow", {{"layers", "8"}});
    check(snow8.name == "minecraft:snow_layer", "snow -> snow_layer (layers=8)");
    expectProp<bool>(snow8, "covered_bit", false);
    expectProp<int>(snow8, "height", 7);

    // State and orientation fixes
    const BambooStalkTypeConverter bamboo;
    const BedrockBlock bambooBlock = bamboo.convert("minecraft:bamboo", {{"age", "1"}, {"leaves", "large"}});
    expectProp<std::string>(bambooBlock, "bamboo_stalk_thickness", "thick");
    expectProp<std::string>(bambooBlock, "bamboo_leaf_size", "large_leaves");
    expectProp<bool>(bambooBlock, "age_bit", false);

    const DecoratedPotTypeConverter decoratedPot;
    expectProp<int>(decoratedPot.convert("minecraft:decorated_pot", {{"facing", "east"}}), "direction", 1);
    expectProp<int>(decoratedPot.convert("minecraft:decorated_pot", {{"facing", "west"}}), "direction", 3);

    const DropperTypeConverter dropper;
    const BedrockBlock dropperBlock = dropper.convert("minecraft:dropper", {{"facing", "up"}, {"triggered", "true"}});
    expectProp<int>(dropperBlock, "facing_direction", 1);
    expectProp<bool>(dropperBlock, "triggered_bit", true);

    const EndRodTypeConverter endRod;
    expectProp<int>(endRod.convert("minecraft:end_rod", {{"facing", "north"}}), "facing_direction", 3);
    expectProp<int>(endRod.convert("minecraft:end_rod", {{"facing", "east"}}), "facing_direction", 4);

    const HugeMushroomTypeConverter hugeMushroom;
    expectProp<int>(
        hugeMushroom.convert("minecraft:brown_mushroom_block", {{"north", "true"}, {"west", "true"}}),
        "huge_mushroom_bits",
        1
    );
    expectProp<int>(
        hugeMushroom.convert("minecraft:brown_mushroom_block", {{"down", "true"}}),
        "huge_mushroom_bits",
        14
    );
    expectProp<int>(
        hugeMushroom.convert("minecraft:mushroom_stem", {{"north", "true"}, {"south", "true"}}),
        "huge_mushroom_bits",
        10
    );
    expectProp<int>(
        hugeMushroom.convert("minecraft:mushroom_stem", {{"up", "true"}}),
        "huge_mushroom_bits",
        15
    );

    const JigsawTypeConverter jigsaw;
    const BedrockBlock jigsawDownEast = jigsaw.convert("minecraft:jigsaw", {{"orientation", "down_east"}});
    expectProp<int>(jigsawDownEast, "facing_direction", 0);
    expectProp<int>(jigsawDownEast, "rotation", 3);
    const BedrockBlock jigsawDownWest = jigsaw.convert("minecraft:jigsaw", {{"orientation", "down_west"}});
    expectProp<int>(jigsawDownWest, "facing_direction", 0);
    expectProp<int>(jigsawDownWest, "rotation", 1);

    const PistonTypeConverter piston;
    const BedrockBlock pistonUp = piston.convert("minecraft:piston", {{"facing", "up"}});
    check(pistonUp.name == "minecraft:piston", "piston name");
    expectProp<int>(pistonUp, "facing_direction", 1);
    const BedrockBlock pistonHead = piston.convert("minecraft:piston_head", {{"facing", "north"}, {"type", "sticky"}});
    check(pistonHead.name == "minecraft:sticky_piston_arm_collision", "piston_head sticky");
    expectProp<int>(pistonHead, "facing_direction", 3);

    // Redstone
    const ComparatorTypeConverter comparator;
    const BedrockBlock poweredComparator = comparator.convert(
        "minecraft:comparator",
        {{"facing", "north"}, {"mode", "subtract"}, {"powered", "true"}}
    );
    check(poweredComparator.name == "minecraft:powered_comparator", "comparator powered=true");
    expectProp<std::string>(poweredComparator, "minecraft:cardinal_direction", "north");
    expectProp<bool>(poweredComparator, "output_lit_bit", true);
    expectProp<bool>(poweredComparator, "output_subtract_bit", true);
    const BedrockBlock unpoweredComparator = comparator.convert(
        "minecraft:comparator",
        {{"facing", "south"}, {"mode", "compare"}, {"powered", "false"}}
    );
    check(unpoweredComparator.name == "minecraft:unpowered_comparator", "comparator powered=false");
    expectProp<bool>(unpoweredComparator, "output_lit_bit", false);
    expectProp<bool>(unpoweredComparator, "output_subtract_bit", false);

    const RepeaterTypeConverter repeater;
    const BedrockBlock poweredRepeater = repeater.convert(
        "minecraft:repeater",
        {{"facing", "east"}, {"delay", "3"}, {"locked", "true"}, {"powered", "true"}}
    );
    check(poweredRepeater.name == "minecraft:powered_repeater", "repeater powered=true");
    expectProp<std::string>(poweredRepeater, "minecraft:cardinal_direction", "east");
    expectProp<int>(poweredRepeater, "repeater_delay", 2);
    expectProp<bool>(poweredRepeater, "locked", true);

    const LeverTypeConverter lever;
    const BedrockBlock wallLever = lever.convert(
        "minecraft:lever",
        {{"face", "wall"}, {"facing", "west"}, {"powered", "true"}}
    );
    expectProp<std::string>(wallLever, "lever_direction", "west");
    expectProp<bool>(wallLever, "open_bit", true);
    const BedrockBlock floorLever = lever.convert(
        "minecraft:lever",
        {{"face", "floor"}, {"facing", "north"}, {"powered", "false"}}
    );
    expectProp<std::string>(floorLever, "lever_direction", "up_north_south");
    expectProp<bool>(floorLever, "open_bit", false);
    const BedrockBlock ceilingLever = lever.convert(
        "minecraft:lever",
        {{"face", "ceiling"}, {"facing", "east"}, {"powered", "true"}}
    );
    expectProp<std::string>(ceilingLever, "lever_direction", "down_east_west");
    expectProp<bool>(ceilingLever, "open_bit", true);

    const ObserverTypeConverter observer;
    const BedrockBlock observerBlock = observer.convert("minecraft:observer", {{"facing", "up"}, {"powered", "true"}});
    expectProp<std::string>(observerBlock, "minecraft:facing_direction", "up");
    expectProp<bool>(observerBlock, "powered_bit", true);

    const TripwireTypeConverter tripwire;
    const BedrockBlock tripwireBlock = tripwire.convert(
        "minecraft:tripwire",
        {{"attached", "true"}, {"disarmed", "true"}, {"powered", "true"}, {"north", "true"}, {"east", "true"}}
    );
    check(tripwireBlock.name == "minecraft:trip_wire", "tripwire -> trip_wire");
    expectProp<bool>(tripwireBlock, "attached_bit", true);
    expectProp<bool>(tripwireBlock, "disarmed_bit", true);
    expectProp<bool>(tripwireBlock, "powered_bit", true);
    expectProp<bool>(tripwireBlock, "suspended_bit", true);
    expectProp<bool>(tripwireBlock, "minecraft:connection_north", true);
    expectProp<bool>(tripwireBlock, "minecraft:connection_east", true);
    expectProp<bool>(tripwireBlock, "minecraft:connection_south", false);
    expectProp<bool>(tripwireBlock, "minecraft:connection_west", false);

    const TripWireHookTypeConverter tripwireHook;
    const BedrockBlock hookBlock = tripwireHook.convert(
        "minecraft:tripwire_hook",
        {{"facing", "north"}, {"attached", "true"}, {"powered", "true"}}
    );
    expectProp<int>(hookBlock, "direction", 2);
    expectProp<bool>(hookBlock, "attached_bit", true);
    expectProp<bool>(hookBlock, "powered_bit", true);

    const TntTypeConverter tnt;
    expectProp<bool>(tnt.convert("minecraft:tnt", {{"unstable", "true"}}), "explode_bit", true);

    // Copper and lighting
    const WeatheringCopperBulbTypeConverter copperBulb;
    const BedrockBlock bulbBlock = copperBulb.convert("minecraft:copper_bulb", {{"lit", "true"}, {"powered", "true"}});
    expectProp<bool>(bulbBlock, "lit", true);
    expectProp<bool>(bulbBlock, "powered_bit", true);

    const WeatheringCopperDoorTypeConverter copperDoor;
    const BedrockBlock doorBlock = copperDoor.convert(
        "minecraft:copper_door",
        {{"facing", "north"}, {"half", "upper"}, {"hinge", "right"}, {"open", "true"}}
    );
    expectProp<std::string>(doorBlock, "minecraft:cardinal_direction", "east");
    expectProp<bool>(doorBlock, "upper_block_bit", true);
    expectProp<bool>(doorBlock, "door_hinge_bit", true);
    expectProp<bool>(doorBlock, "open_bit", true);

    const WeatheringCopperStairTypeConverter copperStair;
    const BedrockBlock cutCopperStairs = copperStair.convert(
        "minecraft:cut_copper_stairs",
        {{"facing", "south"}, {"half", "top"}, {"shape", "outer_right"}}
    );
    expectProp<int>(cutCopperStairs, "weirdo_direction", 2);
    expectProp<bool>(cutCopperStairs, "upside_down_bit", true);
    expectProp<std::string>(cutCopperStairs, "minecraft:corner", "outer_right");

    const LanternTypeConverter lantern;
    expectProp<bool>(lantern.convert("minecraft:lantern", {{"hanging", "true"}}), "hanging", true);

    const LightningRodTypeConverter lightningRod;
    const BedrockBlock waxedRod = lightningRod.convert(
        "minecraft:waxed_lightning_rod",
        {{"facing", "east"}, {"powered", "true"}}
    );
    check(waxedRod.name == "minecraft:waxed_lightning_rod", "waxed_lightning_rod name");
    expectProp<int>(waxedRod, "facing_direction", 5);
    expectProp<bool>(waxedRod, "powered_bit", true);

    // Crops and plants
    const MangroveLeavesTypeConverter mangroveLeaves;
    const BedrockBlock leavesBlock = mangroveLeaves.convert("minecraft:mangrove_leaves", {{"persistent", "true"}});
    expectProp<bool>(leavesBlock, "persistent_bit", true);
    expectProp<bool>(leavesBlock, "update_bit", false);

    const MangrovePropaguleTypeConverter mangrovePropagule;
    const BedrockBlock propagule = mangrovePropagule.convert(
        "minecraft:mangrove_propagule",
        {{"hanging", "true"}, {"age", "3"}}
    );
    expectProp<bool>(propagule, "hanging", true);
    expectProp<int>(propagule, "propagule_stage", 3);

    const MossyCarpetTypeConverter mossyCarpet;
    const BedrockBlock paleMoss = mossyCarpet.convert(
        "minecraft:pale_moss_carpet",
        {{"bottom", "false"}, {"east", "low"}, {"north", "tall"}, {"south", "none"}}
    );
    expectProp<bool>(paleMoss, "upper_block_bit", true);
    expectProp<std::string>(paleMoss, "pale_moss_carpet_side_east", "short");
    expectProp<std::string>(paleMoss, "pale_moss_carpet_side_north", "tall");
    expectProp<std::string>(paleMoss, "pale_moss_carpet_side_south", "none");
    expectProp<std::string>(paleMoss, "pale_moss_carpet_side_west", "none");

    const NetherWartTypeConverter netherWart;
    expectProp<int>(netherWart.convert("minecraft:nether_wart", {{"age", "3"}}), "age", 3);

    const PitcherCropTypeConverter pitcherCrop;
    const BedrockBlock pitcher = pitcherCrop.convert("minecraft:pitcher_crop", {{"age", "4"}, {"half", "upper"}});
    expectProp<int>(pitcher, "growth", 7);
    expectProp<bool>(pitcher, "upper_block_bit", true);

    const PotatoTypeConverter potato;
    expectProp<int>(potato.convert("minecraft:potatoes", {{"age", "7"}}), "growth", 7);

    const StemTypeConverter stem;
    const BedrockBlock melonStem = stem.convert("minecraft:melon_stem", {{"age", "5"}});
    expectProp<int>(melonStem, "facing_direction", 0);
    expectProp<int>(melonStem, "growth", 5);

    const SugarCaneTypeConverter sugarCane;
    const BedrockBlock reeds = sugarCane.convert("minecraft:sugar_cane", {{"age", "15"}});
    check(reeds.name == "minecraft:reeds", "sugar_cane -> reeds");
    expectProp<int>(reeds, "age", 15);

    const SweetBerryBushTypeConverter sweetBerryBush;
    expectProp<int>(sweetBerryBush.convert("minecraft:sweet_berry_bush", {{"age", "3"}}), "growth", 3);

    const TallFlowerTypeConverter tallFlower;
    expectProp<bool>(tallFlower.convert("minecraft:sunflower", {{"half", "upper"}}), "upper_block_bit", true);

    const TallSeagrassTypeConverter tallSeagrass;
    const BedrockBlock seagrass = tallSeagrass.convert("minecraft:tall_seagrass", {{"half", "upper"}});
    check(seagrass.name == "minecraft:seagrass", "tall_seagrass -> seagrass");
    expectProp<std::string>(seagrass, "sea_grass_type", "double_top");

    const TorchflowerCropTypeConverter torchflowerCrop;
    expectProp<int>(torchflowerCrop.convert("minecraft:torchflower_crop", {{"age", "1"}}), "growth", 4);

    const SmallDripleafTypeConverter smallDripleaf;
    const BedrockBlock dripleaf = smallDripleaf.convert(
        "minecraft:small_dripleaf",
        {{"facing", "east"}, {"half", "upper"}}
    );
    check(dripleaf.name == "minecraft:small_dripleaf_block", "small_dripleaf -> small_dripleaf_block");
    expectProp<std::string>(dripleaf, "minecraft:cardinal_direction", "north");
    expectProp<bool>(dripleaf, "upper_block_bit", true);

    const VineTypeConverter vine;
    expectProp<int>(vine.convert("minecraft:vine", {{"south", "true"}, {"north", "true"}}), "vine_direction_bits", 5);

    // Multiface, sculk, trial, and eggs
    const MultifaceTypeConverter multiface;
    expectProp<int>(
        multiface.convert("minecraft:resin_clump", {{"down", "true"}, {"up", "true"}, {"east", "true"}}),
        "multi_face_direction_bits",
        35
    );

    const SculkVeinTypeConverter sculkVein;
    expectProp<int>(
        sculkVein.convert("minecraft:sculk_vein", {{"south", "true"}, {"west", "true"}, {"north", "true"}}),
        "multi_face_direction_bits",
        28
    );

    const SculkCatalystTypeConverter sculkCatalyst;
    expectProp<bool>(sculkCatalyst.convert("minecraft:sculk_catalyst", {{"bloom", "true"}}), "bloom", true);

    const SculkSensorTypeConverter sculkSensor;
    expectProp<int>(
        sculkSensor.convert("minecraft:sculk_sensor", {{"sculk_sensor_phase", "cooldown"}}),
        "sculk_sensor_phase",
        2
    );

    const SculkShriekerTypeConverter sculkShrieker;
    const BedrockBlock shrieker = sculkShrieker.convert(
        "minecraft:sculk_shrieker",
        {{"shrieking", "true"}, {"can_summon", "true"}}
    );
    expectProp<bool>(shrieker, "active", true);
    expectProp<bool>(shrieker, "can_summon", true);

    const TrialSpawnerTypeConverter trialSpawner;
    const BedrockBlock spawner = trialSpawner.convert(
        "minecraft:trial_spawner",
        {{"ominous", "true"}, {"trial_spawner_state", "waiting_for_reward_ejection"}}
    );
    expectProp<bool>(spawner, "ominous", true);
    expectProp<int>(spawner, "trial_spawner_state", 3);

    const VaultTypeConverter vault;
    const BedrockBlock vaultBlock = vault.convert(
        "minecraft:vault",
        {{"facing", "west"}, {"ominous", "true"}, {"vault_state", "unlocking"}}
    );
    expectProp<std::string>(vaultBlock, "minecraft:cardinal_direction", "west");
    expectProp<bool>(vaultBlock, "ominous", true);
    expectProp<std::string>(vaultBlock, "vault_state", "unlocking");

    const SnifferEggTypeConverter snifferEgg;
    expectProp<std::string>(snifferEgg.convert("minecraft:sniffer_egg", {{"hatch", "2"}}), "cracked_state", "max_cracked");

    const TurtleEggTypeConverter turtleEgg;
    const BedrockBlock turtle = turtleEgg.convert("minecraft:turtle_egg", {{"eggs", "3"}, {"hatch", "1"}});
    expectProp<std::string>(turtle, "turtle_egg_count", "three_egg");
    expectProp<std::string>(turtle, "cracked_state", "cracked");

    const SeaPickleTypeConverter seaPickle;
    const BedrockBlock pickle = seaPickle.convert("minecraft:sea_pickle", {{"pickles", "4"}, {"waterlogged", "false"}});
    expectProp<int>(pickle, "cluster_count", 3);
    expectProp<bool>(pickle, "dead_bit", true);

    // Utility, fluids, and portal
    const InfestedRotatedPillarTypeConverter infestedPillar;
    expectProp<std::string>(infestedPillar.convert("minecraft:infested_deepslate", {{"axis", "x"}}), "pillar_axis", "x");

    const LadderTypeConverter ladder;
    expectProp<int>(ladder.convert("minecraft:ladder", {{"facing", "east"}}), "facing_direction", 5);

    const LecternTypeConverter lectern;
    const BedrockBlock lecternBlock = lectern.convert("minecraft:lectern", {{"facing", "west"}, {"powered", "true"}});
    expectProp<std::string>(lecternBlock, "minecraft:cardinal_direction", "west");
    expectProp<bool>(lecternBlock, "powered_bit", true);

    const LightTypeConverter light;
    check(light.convert("minecraft:light", {{"level", "12"}}).name == "minecraft:light_block_12", "light -> light_block_12");

    const LiquidTypeConverter liquid;
    const BedrockBlock stillWater = liquid.convert("minecraft:water", {{"level", "0"}});
    check(stillWater.name == "minecraft:water", "water level=0");
    expectProp<int>(stillWater, "liquid_depth", 0);
    const BedrockBlock flowingWater = liquid.convert("minecraft:water", {{"level", "5"}});
    check(flowingWater.name == "minecraft:flowing_water", "water level=5 -> flowing_water");
    expectProp<int>(flowingWater, "liquid_depth", 5);
    const BedrockBlock flowingLava = liquid.convert("minecraft:lava", {{"level", "3"}});
    check(flowingLava.name == "minecraft:flowing_lava", "lava level=3 -> flowing_lava");
    expectProp<int>(flowingLava, "liquid_depth", 3);

    const LoomTypeConverter loom;
    expectProp<int>(loom.convert("minecraft:loom", {{"facing", "north"}}), "direction", 2);

    const NetherPortalTypeConverter netherPortal;
    const BedrockBlock portal = netherPortal.convert("minecraft:nether_portal", {{"axis", "z"}});
    check(portal.name == "minecraft:portal", "nether_portal -> portal");
    expectProp<std::string>(portal, "portal_axis", "z");

    const PointedDripstoneTypeConverter pointedDripstone;
    const BedrockBlock dripstone = pointedDripstone.convert(
        "minecraft:pointed_dripstone",
        {{"thickness", "tip_merge"}, {"vertical_direction", "down"}}
    );
    expectProp<std::string>(dripstone, "dripstone_thickness", "merge");
    expectProp<bool>(dripstone, "hanging", true);

    const RespawnAnchorTypeConverter respawnAnchor;
    expectProp<int>(respawnAnchor.convert("minecraft:respawn_anchor", {{"charges", "4"}}), "respawn_anchor_charge", 4);

    const ScaffoldingTypeConverter scaffolding;
    const BedrockBlock scaffoldingBlock = scaffolding.convert(
        "minecraft:scaffolding",
        {{"bottom", "true"}, {"distance", "3"}}
    );
    expectProp<bool>(scaffoldingBlock, "bottom", true);
    expectProp<int>(scaffoldingBlock, "stability", 3);
    expectProp<bool>(scaffoldingBlock, "stability_check", true);

    const StonecutterTypeConverter stonecutter;
    const BedrockBlock stonecutterBlock = stonecutter.convert("minecraft:stonecutter", {{"facing", "north"}});
    check(stonecutterBlock.name == "minecraft:stonecutter_block", "stonecutter -> stonecutter_block");
    expectProp<std::string>(stonecutterBlock, "minecraft:cardinal_direction", "north");

    const StructureTypeConverter structure;
    expectProp<std::string>(structure.convert("minecraft:structure_block", {{"mode", "save"}}), "structure_block_type", "save");

    const TrappedChestTypeConverter trappedChest;
    expectProp<std::string>(
        trappedChest.convert("minecraft:trapped_chest", {{"facing", "east"}}),
        "minecraft:cardinal_direction",
        "east"
    );

    const WitherSkullTypeConverter witherSkull;
    expectProp<int>(
        witherSkull.convert("minecraft:wither_skeleton_skull", {{"rotation", "8"}}),
        "facing_direction",
        1
    );
}

void testJavaPropertiesFlatMap() {
    const JavaPropertiesMap emptyProps;
    check(getProp(emptyProps, "facing") == "", "getProp empty default fallback");
    check(getProp(emptyProps, "facing", "north") == "north", "getProp empty custom fallback");

    const JavaPropertiesMap props = {
        {"facing", "east"},
        {"half", "top"},
        {"open", "true"},
    };
    check(getProp(props, "facing") == "east", "getProp hit first");
    check(getProp(props, "open") == "true", "getProp hit last");
    check(getProp(props, "missing") == "", "getProp missing default fallback");
    check(getProp(props, "missing", "fallback") == "fallback", "getProp missing custom fallback");

    const JavaBlockState emptyState = nlohmann::json::parse(R"({"id": 1})").get<JavaBlockState>();
    check(emptyState.id == 1 && !emptyState.is_default && emptyState.properties.empty(), "from_json missing properties");

    const JavaBlockState nonObjectState = nlohmann::json::parse(R"({"id": 2, "properties": null})").get<JavaBlockState>();
    check(nonObjectState.id == 2 && nonObjectState.properties.empty(), "from_json non-object properties");

    JavaBlockState reused;
    reused.properties = {{"stale", "value"}};
    from_json(nlohmann::json::parse(R"({"id": 3, "default": true, "properties": {}})"), reused);
    check(reused.id == 3 && reused.is_default && reused.properties.empty(), "from_json empty properties clears prior");

    const JavaBlockState state = nlohmann::json::parse(
        R"({"id": 42, "default": false, "properties": {"waterlogged": "false", "facing": "north", "axis": "y"}})"
    ).get<JavaBlockState>();
    check(state.id == 42 && !state.is_default, "from_json metadata");
    check(state.properties.size() == 3, "from_json property count");
    check(state.properties[0].first == "axis" && state.properties[0].second == "y", "from_json sorted index 0");
    check(state.properties[1].first == "facing" && state.properties[1].second == "north", "from_json sorted index 1");
    check(state.properties[2].first == "waterlogged" && state.properties[2].second == "false", "from_json sorted index 2");
    check(getProp(state.properties, "facing") == "north", "getProp after from_json");
}

}  // namespace

int main() {
    initMinecraftBlocks();
    testIntRange();
    testJavaPropertiesFlatMap();
    testBlockStateConverters();
    testPortedConverters();
    testJava264Converters();
    testFixedAndImplementedConverters();

    if (g_failures > 0) {
        std::cerr << g_failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "All vanilla-mappings unit tests passed\n";
    return 0;
}
