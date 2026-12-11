#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <nlohmann/json.hpp>

#include "BlockTypeConverters/AmethystCluster.hpp"
#include "BlockTypeConverters/Anvil.hpp"
#include "BlockTypeConverters/AttachedStem.hpp"
#include "BlockTypeConverters/Bamboo.hpp"
#include "BlockTypeConverters/Banner.hpp"
#include "BlockTypeConverters/Barrel.hpp"
#include "BlockTypeConverters/BaseClass.hpp"
#include "BlockTypeConverters/BaseCoralFan.hpp"
#include "BlockTypeConverters/Bed.hpp"
#include "BlockTypeConverters/Beehive.hpp"
#include "BlockTypeConverters/Beetroot.hpp"
#include "BlockTypeConverters/Bell.hpp"
#include "BlockTypeConverters/BigDripleaf.hpp"
#include "BlockTypeConverters/BigDripleafStem.hpp"
#include "BlockTypeConverters/BlastFurnace.hpp"
#include "BlockTypeConverters/BrewingStand.hpp"
#include "BlockTypeConverters/BrittleIce.hpp"
#include "BlockTypeConverters/Brushable.hpp"
#include "BlockTypeConverters/BubbleColumn.hpp"
#include "BlockTypeConverters/Button.hpp"
#include "BlockTypeConverters/Cactus.hpp"
#include "BlockTypeConverters/Cake.hpp"
#include "BlockTypeConverters/CalibratedSculkSensor.hpp"
#include "BlockTypeConverters/Campfire.hpp"
#include "BlockTypeConverters/Candle.hpp"
#include "BlockTypeConverters/CandleCake.hpp"
#include "BlockTypeConverters/Carrot.hpp"
#include "BlockTypeConverters/Cauldron.hpp"
#include "BlockTypeConverters/CaveVines.hpp"
#include "BlockTypeConverters/CaveVinesPlant.hpp"
#include "BlockTypeConverters/Chain.hpp"
#include "BlockTypeConverters/Chest.hpp"
#include "BlockTypeConverters/ChiseledBookShelf.hpp"
#include "BlockTypeConverters/ChorusFlower.hpp"
#include "BlockTypeConverters/Cocoa.hpp"
#include "BlockTypeConverters/Command.hpp"
#include "BlockTypeConverters/Comparator.hpp"
#include "BlockTypeConverters/Composter.hpp"
#include "BlockTypeConverters/CopperBulbBlock.hpp"
#include "BlockTypeConverters/CopperChest.hpp"
#include "BlockTypeConverters/CopperGolemStatue.hpp"
#include "BlockTypeConverters/CoralFan.hpp"
#include "BlockTypeConverters/CoralWallFan.hpp"
#include "BlockTypeConverters/Crafter.hpp"
#include "BlockTypeConverters/CreakingHeart.hpp"
#include "BlockTypeConverters/Crop.hpp"
#include "BlockTypeConverters/DaylightDetector.hpp"
#include "BlockTypeConverters/DecoratedPot.hpp"
#include "BlockTypeConverters/Dispenser.hpp"
#include "BlockTypeConverters/Door.hpp"
#include "BlockTypeConverters/DoublePlant.hpp"
#include "BlockTypeConverters/DriedGhast.hpp"
#include "BlockTypeConverters/Dropper.hpp"
#include "BlockTypeConverters/EndPortalFrame.hpp"
#include "BlockTypeConverters/EndRod.hpp"
#include "BlockTypeConverters/EnderChest.hpp"
#include "BlockTypeConverters/Farm.hpp"
#include "BlockTypeConverters/Farmland.hpp"
#include "BlockTypeConverters/FenceGate.hpp"
#include "BlockTypeConverters/Fire.hpp"
#include "BlockTypeConverters/FlowerBed.hpp"
#include "BlockTypeConverters/FlowerPot.hpp"
#include "BlockTypeConverters/FrostedIce.hpp"
#include "BlockTypeConverters/Furnace.hpp"
#include "BlockTypeConverters/GlazedTerracotta.hpp"
#include "BlockTypeConverters/GlowLichen.hpp"
#include "BlockTypeConverters/Grindstone.hpp"
#include "BlockTypeConverters/HangingMoss.hpp"
#include "BlockTypeConverters/Hay.hpp"
#include "BlockTypeConverters/Hopper.hpp"
#include "BlockTypeConverters/HugeMushroom.hpp"
#include "BlockTypeConverters/IceCrystal.hpp"
#include "BlockTypeConverters/Icicle.hpp"
#include "BlockTypeConverters/InfestedRotatedPillar.hpp"
#include "BlockTypeConverters/Jigsaw.hpp"
#include "BlockTypeConverters/Kelp.hpp"
#include "BlockTypeConverters/Ladder.hpp"
#include "BlockTypeConverters/Lantern.hpp"
#include "BlockTypeConverters/LeafLitter.hpp"
#include "BlockTypeConverters/Leaves.hpp"
#include "BlockTypeConverters/Lectern.hpp"
#include "BlockTypeConverters/Lever.hpp"
#include "BlockTypeConverters/Light.hpp"
#include "BlockTypeConverters/LightningRod.hpp"
#include "BlockTypeConverters/Liquid.hpp"
#include "BlockTypeConverters/Loom.hpp"
#include "BlockTypeConverters/MangroveLeaves.hpp"
#include "BlockTypeConverters/MangrovePropagule.hpp"
#include "BlockTypeConverters/MossyCarpet.hpp"
#include "BlockTypeConverters/Multiface.hpp"
#include "BlockTypeConverters/NetherPortal.hpp"
#include "BlockTypeConverters/NetherWart.hpp"
#include "BlockTypeConverters/Observer.hpp"
#include "BlockTypeConverters/ParticleLeaves.hpp"
#include "BlockTypeConverters/PinkPetals.hpp"
#include "BlockTypeConverters/Pistons.hpp"
#include "BlockTypeConverters/PitcherCrop.hpp"
#include "BlockTypeConverters/PointedDripstone.hpp"
#include "BlockTypeConverters/Potato.hpp"
#include "BlockTypeConverters/PotentSulfur.hpp"
#include "BlockTypeConverters/PressurePlate.hpp"
#include "BlockTypeConverters/Pumpkin.hpp"
#include "BlockTypeConverters/Rails.hpp"
#include "BlockTypeConverters/RedstoneTorch.hpp"
#include "BlockTypeConverters/RedstoneWire.hpp"
#include "BlockTypeConverters/Repeater.hpp"
#include "BlockTypeConverters/RespawnAnchor.hpp"
#include "BlockTypeConverters/RotatedPillar.hpp"
#include "BlockTypeConverters/Sapling.hpp"
#include "BlockTypeConverters/Scaffolding.hpp"
#include "BlockTypeConverters/SculkCatalyst.hpp"
#include "BlockTypeConverters/SculkSensor.hpp"
#include "BlockTypeConverters/SculkShrieker.hpp"
#include "BlockTypeConverters/SculkVein.hpp"
#include "BlockTypeConverters/SeaPickle.hpp"
#include "BlockTypeConverters/Shelf.hpp"
#include "BlockTypeConverters/ShelfMushroom.hpp"
#include "BlockTypeConverters/Signs.hpp"
#include "BlockTypeConverters/Skull.hpp"
#include "BlockTypeConverters/Slab.hpp"
#include "BlockTypeConverters/SmallDripleaf.hpp"
#include "BlockTypeConverters/Smoker.hpp"
#include "BlockTypeConverters/SnifferEgg.hpp"
#include "BlockTypeConverters/Stairs.hpp"
#include "BlockTypeConverters/Stem.hpp"
#include "BlockTypeConverters/Stonecutter.hpp"
#include "BlockTypeConverters/Structure.hpp"
#include "BlockTypeConverters/SugarCane.hpp"
#include "BlockTypeConverters/SulfurSpike.hpp"
#include "BlockTypeConverters/SweetBerryBush.hpp"
#include "BlockTypeConverters/TallFlower.hpp"
#include "BlockTypeConverters/TallSeagrass.hpp"
#include "BlockTypeConverters/TestBlock.hpp"
#include "BlockTypeConverters/TintedParticleLeaves.hpp"
#include "BlockTypeConverters/Tnt.hpp"
#include "BlockTypeConverters/Torch.hpp"
#include "BlockTypeConverters/TorchflowerCrop.hpp"
#include "BlockTypeConverters/Trapdoor.hpp"
#include "BlockTypeConverters/TrappedChest.hpp"
#include "BlockTypeConverters/TrialSpawner.hpp"
#include "BlockTypeConverters/TripWireHook.hpp"
#include "BlockTypeConverters/Tripwire.hpp"
#include "BlockTypeConverters/TurtleEgg.hpp"
#include "BlockTypeConverters/TwistingVines.hpp"
#include "BlockTypeConverters/UntintedParticleLeaves.hpp"
#include "BlockTypeConverters/Vault.hpp"
#include "BlockTypeConverters/Vine.hpp"
#include "BlockTypeConverters/Wall.hpp"
#include "BlockTypeConverters/WallBanner.hpp"
#include "BlockTypeConverters/WeatheringCopperBar.hpp"
#include "BlockTypeConverters/WeatheringCopperBulb.hpp"
#include "BlockTypeConverters/WeatheringCopperChain.hpp"
#include "BlockTypeConverters/WeatheringCopperChest.hpp"
#include "BlockTypeConverters/WeatheringCopperDoor.hpp"
#include "BlockTypeConverters/WeatheringCopperGolemStatue.hpp"
#include "BlockTypeConverters/WeatheringCopperStair.hpp"
#include "BlockTypeConverters/WeatheringCopperTrapDoor.hpp"
#include "BlockTypeConverters/WeatheringLantern.hpp"
#include "BlockTypeConverters/WeatheringLightningRod.hpp"
#include "BlockTypeConverters/WeepingVines.hpp"
#include "BlockTypeConverters/WitherSkull.hpp"
#include "Data/JavaBlockTypes.hpp"
#include "Data/MinecraftBlocks.hpp"

namespace {

using ConverterMap = std::unordered_map<std::string, std::shared_ptr<const BlockTypeConverterBase>>;

std::map<std::string, BlockType> getJavaBlockTypes(const std::map<std::string, JavaBlock>& javaBlocks) {
    std::map<std::string, BlockType> blockTypes;
    for (const auto& [blockId, block] : javaBlocks) {
        const std::string blockType = resolveJavaBlockType(blockId, block);
        if (!blockTypes.contains(blockType)) {
            blockTypes.emplace(blockType, BlockType{block.properties});
        }
    }
    return blockTypes;
}

std::map<std::string, std::vector<std::string>> getJavaBlockProperties(const std::map<std::string, JavaBlock>& javaBlocks) {
    std::map<std::string, std::vector<std::string>> blockProperties;
    for (const auto& [blockId, block] : javaBlocks) {
        for (const auto& [propName, values] : block.properties) {
            auto& target = blockProperties[propName];
            for (const auto& value : values) {
                if (std::find(target.begin(), target.end(), value) == target.end()) {
                    target.push_back(value);
                }
            }
        }
    }
    return blockProperties;
}

std::string formatJavaStateString(const JavaPropertiesMap& props) {
    std::string out;
    for (const auto& [key, value] : props) {
        if (!out.empty()) {
            out += ",";
        }
        out += key + "=" + value;
    }
    return out;
}

std::string formatBedrockStateString(const BedrockProperties& props) {
    std::string out;
    for (const auto& [key, value] : props) {
        if (!out.empty()) {
            out += ",";
        }
        out += key + "=" + formatPropertyValue(value);
    }
    return out;
}

nlohmann::ordered_json createBlocksJ2B(
    const std::map<std::string, JavaBlock>& javaBlocks,
    const MojangBlocks& bedrockBlocks,
    const ConverterMap& blockTypeConverters
) {
    std::unordered_set<std::string> bedrockItemNames;
    bedrockItemNames.reserve(bedrockBlocks.data_items.size());
    for (const auto& item : bedrockBlocks.data_items) {
        bedrockItemNames.insert(item.name);
    }

    nlohmann::ordered_json blocksJ2B = nlohmann::ordered_json::object();
    for (const auto& [blockId, block] : javaBlocks) {
        const std::string blockType = resolveJavaBlockType(blockId, block);
        const auto convIt = blockTypeConverters.find(blockType);
        if (convIt == blockTypeConverters.end()) {
            std::cerr << "[BlockJ2B] No block type converter found for block type '" << blockType << "'\n";
            continue;
        }

        const auto& converter = convIt->second;
        for (const auto& state : block.states) {
            const BedrockBlock bedrockBlock = converter->convert(blockId, state.properties);
            if (!bedrockItemNames.contains(bedrockBlock.name)) {
                std::cerr << "[BlockJ2B] No bedrock block found for block id '" << blockId
                          << "' (" << blockType << ")\n";
                continue;
            }

            const std::string javaKey = blockId + "[" + formatJavaStateString(state.properties) + "]";
            const std::string bedrockVal = bedrockBlock.name + "[" + formatBedrockStateString(bedrockBlock.properties) + "]";
            blocksJ2B[javaKey] = bedrockVal;
        }
    }
    return blocksJ2B;
}

void assertBlockTypeConverters(const ConverterMap& converters, const std::map<std::string, JavaBlock>& javaBlocks) {
    const auto blockTypes = getJavaBlockTypes(javaBlocks);
    for (const auto& [blockType, info] : blockTypes) {
        if (!converters.contains(blockType)) {
            std::cerr << "[Registry] Block type converter '" << blockType
                      << "' is not registered in BlockTypeConverters map\n";
        }
    }
}

ConverterMap buildConverterRegistry() {
    auto empty = std::make_shared<EmptyBlockTypeConverter>();
    auto button = std::make_shared<ButtonTypeConverter>();
    auto door = std::make_shared<DoorTypeConverter>();
    auto fenceGate = std::make_shared<FenceGateTypeConverter>();
    auto standingSign = std::make_shared<StandingSignTypeConverter>();
    auto wallSign = std::make_shared<WallSignTypeConverter>();
    auto wallHangingSign = std::make_shared<WallHangingSignTypeConverter>();
    auto ceilingHangingSign = std::make_shared<CeilingHangingSignTypeConverter>();
    auto skull = std::make_shared<SkullTypeConverter>();
    auto wallSkull = std::make_shared<WallSkullTypeConverter>();
    auto coralWallFan = std::make_shared<CoralWallFanTypeConverter>();
    auto cauldron = std::make_shared<CauldronTypeConverter>();
    auto torch = std::make_shared<TorchTypeConverter>();
    auto kelp = std::make_shared<KelpTypeConverter>();
    auto twistingVines = std::make_shared<TwistingVinesTypeConverter>();
    auto weepingVines = std::make_shared<WeepingVinesTypeConverter>();
    auto slab = std::make_shared<SlabTypeConverter>();
    auto rail = std::make_shared<RailTypeConverter>();
    auto piston = std::make_shared<PistonTypeConverter>();
    auto barConnection = std::make_shared<WeatheringCopperBarTypeConverter>();

    ConverterMap converters = {
        {"minecraft:button", button},
        {"minecraft:door", door},
        {"minecraft:fence_gate", fenceGate},

        {"minecraft:standing_sign", standingSign},
        {"minecraft:wall_sign", wallSign},
        {"minecraft:wall_hanging_sign", wallHangingSign},
        {"minecraft:ceiling_hanging_sign", ceilingHangingSign},

        {"minecraft:redstone_wire", std::make_shared<RedstoneWireTypeConverter>()},
        {"minecraft:flower_pot", std::make_shared<FlowerPotTypeConverter>()},

        {"minecraft:skull", skull},
        {"minecraft:player_head", skull},
        {"minecraft:wall_skull", wallSkull},
        {"minecraft:piglinwallskull", wallSkull},
        {"minecraft:player_wall_head", wallSkull},
        {"minecraft:wither_wall_skull", wallSkull},

        {"minecraft:leaves", std::make_shared<LeavesTypeConverter>()},
        {"minecraft:tinted_particle_leaves", std::make_shared<TintedParticleLeavesTypeConverter>()},
        {"minecraft:untinted_particle_leaves", std::make_shared<UntintedParticleLeavesTypeConverter>()},
        {"minecraft:particle_leaves", std::make_shared<ParticleLeavesTypeConverter>()},

        {"minecraft:rotated_pillar", std::make_shared<RotatedPillarTypeConverter>()},
        {"minecraft:weighted_pressure_plate", std::make_shared<WeightedPressurePlateTypeConverter>()},
        {"minecraft:pressure_plate", std::make_shared<PressurePlateTypeConverter>()},
        {"minecraft:bed", std::make_shared<BedTypeConverter>()},
        {"minecraft:wall", std::make_shared<WallTypeConverter>()},
        {"minecraft:coral_wall_fan", coralWallFan},
        {"minecraft:base_coral_wall_fan", coralWallFan},
        {"minecraft:daylight_detector", std::make_shared<DaylightDetectorTypeConverter>()},
        {"minecraft:sapling", std::make_shared<SaplingTypeConverter>()},
        {"minecraft:bamboo_sapling", std::make_shared<BambooSaplingTypeConverter>()},

        {"minecraft:cauldron", cauldron},
        {"minecraft:lava_cauldron", cauldron},
        {"minecraft:layered_cauldron", cauldron},

        {"minecraft:pumpkin", std::make_shared<PumpkinTypeConverter>()},
        {"minecraft:jack_o_lantern", std::make_shared<JackOLanternTypeConverter>()},

        {"minecraft:torch", torch},
        {"minecraft:wall_torch", torch},
        {"minecraft:redstone_wall_torch", torch},

        {"minecraft:kelp", kelp},
        {"minecraft:kelp_plant", kelp},

        {"minecraft:twisting_vines", twistingVines},
        {"minecraft:twisting_vines_plant", twistingVines},
        {"minecraft:weeping_vines", weepingVines},
        {"minecraft:weeping_vines_plant", weepingVines},

        {"minecraft:slab", slab},
        {"minecraft:weathering_copper_slab", slab},

        {"minecraft:stair", std::make_shared<StairsTypeConverter>()},
        {"minecraft:trapdoor", std::make_shared<TrapdoorTypeConverter>()},

        {"minecraft:rail", rail},
        {"minecraft:detector_rail", rail},
        {"minecraft:powered_rail", rail},

        {"minecraft:amethyst_cluster", std::make_shared<AmethystClusterTypeConverter>()},
        {"minecraft:anvil", std::make_shared<AnvilTypeConverter>()},

        {"minecraft:moving_piston", empty},
        {"minecraft:piston_base", piston},
        {"minecraft:piston_head", piston},

        {"minecraft:base_coral_fan", std::make_shared<BaseCoralFanTypeConverter>()},
        {"minecraft:attached_stem", std::make_shared<AttachedStemTypeConverter>()},
        {"minecraft:bamboo_stalk", std::make_shared<BambooStalkTypeConverter>()},
        {"minecraft:barrel", std::make_shared<BarrelTypeConverter>()},
        {"minecraft:beehive", std::make_shared<BeehiveTypeConverter>()},
        {"minecraft:beetroot", std::make_shared<BeetrootTypeConverter>()},
        {"minecraft:bell", std::make_shared<BellTypeConverter>()},
        {"minecraft:big_dripleaf", std::make_shared<BigDripleafTypeConverter>()},
        {"minecraft:big_dripleaf_stem", std::make_shared<BigDripleafStemTypeConverter>()},
        {"minecraft:banner", std::make_shared<BannerTypeConverter>()},
        {"minecraft:brittle_ice", std::make_shared<BrittleIceTypeConverter>()},
        {"minecraft:candle", std::make_shared<CandleTypeConverter>()},
        {"minecraft:candle_cake", std::make_shared<CandleCakeTypeConverter>()},
        {"minecraft:glazed_terracotta", std::make_shared<GlazedTerracottaTypeConverter>()},
        {"minecraft:wall_banner", std::make_shared<WallBannerTypeConverter>()},
        {"minecraft:blast_furnace", std::make_shared<BlastFurnaceTypeConverter>()},
        {"minecraft:coral_fan", std::make_shared<CoralFanTypeConverter>()},
        {"minecraft:brewing_stand", std::make_shared<BrewingStandTypeConverter>()},
        {"minecraft:huge_mushroom", std::make_shared<HugeMushroomTypeConverter>()},
        {"minecraft:bubble_column", std::make_shared<BubbleColumnTypeConverter>()},
        {"minecraft:cactus", std::make_shared<CactusTypeConverter>()},
        {"minecraft:cake", std::make_shared<CakeTypeConverter>()},
        {"minecraft:calibrated_sculk_sensor", std::make_shared<CalibratedSculkSensorTypeConverter>()},
        {"minecraft:campfire", std::make_shared<CampfireTypeConverter>()},
        {"minecraft:carrot", std::make_shared<CarrotTypeConverter>()},
        {"minecraft:cave_vines", std::make_shared<CaveVinesTypeConverter>()},
        {"minecraft:cave_vines_plant", std::make_shared<CaveVinesPlantTypeConverter>()},
        {"minecraft:chain", std::make_shared<ChainTypeConverter>()},
        {"minecraft:command", std::make_shared<CommandTypeConverter>()},
        {"minecraft:chest", std::make_shared<ChestTypeConverter>()},
        {"minecraft:chiseled_book_shelf", std::make_shared<ChiseledBookShelfTypeConverter>()},
        {"minecraft:chorus_flower", std::make_shared<ChorusFlowerTypeConverter>()},
        {"minecraft:cocoa", std::make_shared<CocoaTypeConverter>()},
        {"minecraft:comparator", std::make_shared<ComparatorTypeConverter>()},
        {"minecraft:composter", std::make_shared<ComposterTypeConverter>()},
        {"minecraft:copper_chest", std::make_shared<CopperChestTypeConverter>()},
        {"minecraft:copper_golem_statue", std::make_shared<CopperGolemStatueTypeConverter>()},
        {"minecraft:weathering_copper_bulb", std::make_shared<WeatheringCopperBulbTypeConverter>()},
        {"minecraft:weathering_copper_door", std::make_shared<WeatheringCopperDoorTypeConverter>()},
        {"minecraft:weathering_copper_trap_door", std::make_shared<WeatheringCopperTrapDoorTypeConverter>()},
        {"minecraft:weathering_copper_trapdoor", std::make_shared<WeatheringCopperTrapdoorTypeConverter>()},
        {"minecraft:weathering_copper_bar", barConnection},
        {"minecraft:weathering_copper_chain", std::make_shared<WeatheringCopperChainTypeConverter>()},
        {"minecraft:weathering_copper_chest", std::make_shared<WeatheringCopperChestTypeConverter>()},
        {"minecraft:weathering_copper_golem_statue", std::make_shared<WeatheringCopperGolemStatueTypeConverter>()},
        {"minecraft:weathering_lantern", std::make_shared<WeatheringLanternTypeConverter>()},
        {"minecraft:weathering_lightning_rod", std::make_shared<WeatheringLightningRodTypeConverter>()},
        {"minecraft:crafter", std::make_shared<CrafterTypeConverter>()},
        {"minecraft:creaking_heart", std::make_shared<CreakingHeartTypeConverter>()},
        {"minecraft:weathering_copper_stair", std::make_shared<WeatheringCopperStairTypeConverter>()},
        {"minecraft:decorated_pot", std::make_shared<DecoratedPotTypeConverter>()},
        {"minecraft:dispenser", std::make_shared<DispenserTypeConverter>()},
        {"minecraft:dried_ghast", std::make_shared<DriedGhastTypeConverter>()},
        {"minecraft:dropper", std::make_shared<DropperTypeConverter>()},
        {"minecraft:end_portal_frame", std::make_shared<EndPortalFrameTypeConverter>()},
        {"minecraft:end_rod", std::make_shared<EndRodTypeConverter>()},
        {"minecraft:ender_chest", std::make_shared<EnderChestTypeConverter>()},
        {"minecraft:farm", std::make_shared<FarmTypeConverter>()},
        {"minecraft:farmland", std::make_shared<FarmlandTypeConverter>()},
        {"minecraft:fire", std::make_shared<FireTypeConverter>()},
        {"minecraft:flower_bed", std::make_shared<FlowerBedTypeConverter>()},
        {"minecraft:frosted_ice", std::make_shared<FrostedIceTypeConverter>()},
        {"minecraft:furnace", std::make_shared<FurnaceTypeConverter>()},
        {"minecraft:glow_lichen", std::make_shared<GlowLichenTypeConverter>()},
        {"minecraft:grindstone", std::make_shared<GrindstoneTypeConverter>()},
        {"minecraft:hay", std::make_shared<HayTypeConverter>()},
        {"minecraft:hopper", std::make_shared<HopperTypeConverter>()},
        {"minecraft:ice_crystal", std::make_shared<IceCrystalTypeConverter>()},
        {"minecraft:icicle", std::make_shared<IcicleTypeConverter>()},
        {"minecraft:infested_rotated_pillar", std::make_shared<InfestedRotatedPillarTypeConverter>()},
        {"minecraft:jigsaw", std::make_shared<JigsawTypeConverter>()},
        {"minecraft:ladder", std::make_shared<LadderTypeConverter>()},
        {"minecraft:lantern", std::make_shared<LanternTypeConverter>()},
        {"minecraft:leaf_litter", std::make_shared<LeafLitterTypeConverter>()},
        {"minecraft:double_plant", std::make_shared<DoublePlantTypeConverter>()},
        {"minecraft:liquid", std::make_shared<LiquidTypeConverter>()},
        {"minecraft:lectern", std::make_shared<LecternTypeConverter>()},
        {"minecraft:lever", std::make_shared<LeverTypeConverter>()},
        {"minecraft:light", std::make_shared<LightTypeConverter>()},
        {"minecraft:lightning_rod", std::make_shared<LightningRodTypeConverter>()},
        {"minecraft:tall_flower", std::make_shared<TallFlowerTypeConverter>()},
        {"minecraft:loom", std::make_shared<LoomTypeConverter>()},
        {"minecraft:mangrove_leaves", std::make_shared<MangroveLeavesTypeConverter>()},
        {"minecraft:mangrove_propagule", std::make_shared<MangrovePropaguleTypeConverter>()},
        {"minecraft:stem", std::make_shared<StemTypeConverter>()},
        {"minecraft:nether_portal", std::make_shared<NetherPortalTypeConverter>()},
        {"minecraft:nether_wart", std::make_shared<NetherWartTypeConverter>()},
        {"minecraft:observer", std::make_shared<ObserverTypeConverter>()},
        {"minecraft:hanging_moss", std::make_shared<HangingMossTypeConverter>()},
        {"minecraft:mossy_carpet", std::make_shared<MossyCarpetTypeConverter>()},
        {"minecraft:pink_petals", std::make_shared<PinkPetalsTypeConverter>()},
        {"minecraft:pitcher_crop", std::make_shared<PitcherCropTypeConverter>()},
        {"minecraft:pointed_dripstone", std::make_shared<PointedDripstoneTypeConverter>()},
        {"minecraft:potato", std::make_shared<PotatoTypeConverter>()},
        {"minecraft:potent_sulfur", std::make_shared<PotentSulfurTypeConverter>()},
        {"minecraft:redstone_torch", std::make_shared<RedstoneTorchTypeConverter>()},
        {"minecraft:repeater", std::make_shared<RepeaterTypeConverter>()},
        {"minecraft:multiface", std::make_shared<MultifaceTypeConverter>()},
        {"minecraft:respawn_anchor", std::make_shared<RespawnAnchorTypeConverter>()},
        {"minecraft:scaffolding", std::make_shared<ScaffoldingTypeConverter>()},
        {"minecraft:sculk_catalyst", std::make_shared<SculkCatalystTypeConverter>()},
        {"minecraft:sculk_sensor", std::make_shared<SculkSensorTypeConverter>()},
        {"minecraft:sculk_shrieker", std::make_shared<SculkShriekerTypeConverter>()},
        {"minecraft:sculk_vein", std::make_shared<SculkVeinTypeConverter>()},
        {"minecraft:sea_pickle", std::make_shared<SeaPickleTypeConverter>()},
        {"minecraft:shelf", std::make_shared<ShelfTypeConverter>()},
        {"minecraft:shelf_mushroom", std::make_shared<ShelfMushroomTypeConverter>()},
        {"minecraft:small_dripleaf", std::make_shared<SmallDripleafTypeConverter>()},
        {"minecraft:smoker", std::make_shared<SmokerTypeConverter>()},
        {"minecraft:sniffer_egg", std::make_shared<SnifferEggTypeConverter>()},
        {"minecraft:stonecutter", std::make_shared<StonecutterTypeConverter>()},
        {"minecraft:structure", std::make_shared<StructureTypeConverter>()},
        {"minecraft:sugar_cane", std::make_shared<SugarCaneTypeConverter>()},
        {"minecraft:sulfur_spike", std::make_shared<SulfurSpikeTypeConverter>()},
        {"minecraft:brushable", std::make_shared<BrushableTypeConverter>()},
        {"minecraft:sweet_berry_bush", std::make_shared<SweetBerryBushTypeConverter>()},
        {"minecraft:tall_seagrass", std::make_shared<TallSeagrassTypeConverter>()},
        {"minecraft:test", std::make_shared<TestBlockTypeConverter>()},
        {"minecraft:tnt", std::make_shared<TntTypeConverter>()},
        {"minecraft:torchflower_crop", std::make_shared<TorchflowerCropTypeConverter>()},
        {"minecraft:trapped_chest", std::make_shared<TrappedChestTypeConverter>()},
        {"minecraft:trial_spawner", std::make_shared<TrialSpawnerTypeConverter>()},
        {"minecraft:tripwire", std::make_shared<TripwireTypeConverter>()},
        {"minecraft:trip_wire_hook", std::make_shared<TripWireHookTypeConverter>()},
        {"minecraft:turtle_egg", std::make_shared<TurtleEggTypeConverter>()},
        {"minecraft:vault", std::make_shared<VaultTypeConverter>()},
        {"minecraft:vine", std::make_shared<VineTypeConverter>()},
        {"minecraft:copper_bulb_block", std::make_shared<CopperBulbBlockTypeConverter>()},
        {"minecraft:crop", std::make_shared<CropTypeConverter>()},
        {"minecraft:wither_skull", std::make_shared<WitherSkullTypeConverter>()},

        // Zero-property or passthrough blocks
        {"minecraft:fence", barConnection},
        {"minecraft:stained_glass_pane", barConnection},
        {"minecraft:iron_bars", barConnection},
        {"minecraft:block", empty},
        {"minecraft:air", empty},
        {"minecraft:flower", empty},
        {"minecraft:amethyst", empty},
        {"minecraft:azalea", empty},
        {"minecraft:barrier", empty},
        {"minecraft:beacon", empty},
        {"minecraft:wool_carpet", empty},
        {"minecraft:concrete_powder", empty},
        {"minecraft:shulker_box", empty},
        {"minecraft:stained_glass", empty},
        {"minecraft:half_transparent", empty},
        {"minecraft:coral_plant", empty},
        {"minecraft:coral", empty},
        {"minecraft:mushroom", empty},
        {"minecraft:budding_amethyst", empty},
        {"minecraft:cartography_table", empty},
        {"minecraft:weathering_copper_full", empty},
        {"minecraft:chorus_plant", empty},
        {"minecraft:eyeblossom", empty},
        {"minecraft:drop_experience", empty},
        {"minecraft:conduit", empty},
        {"minecraft:web", empty},
        {"minecraft:weathering_copper_grate", empty},
        {"minecraft:crafting_table", empty},
        {"minecraft:fungus", empty},
        {"minecraft:nylium", empty},
        {"minecraft:roots", empty},
        {"minecraft:crying_obsidian", empty},
        {"minecraft:base_coral_plant", empty},
        {"minecraft:dead_bush", empty},
        {"minecraft:dirt_path", empty},
        {"minecraft:redstone_ore", empty},
        {"minecraft:dragon_egg", empty},
        {"minecraft:enchantment_table", empty},
        {"minecraft:end_gateway", empty},
        {"minecraft:end_portal", empty},
        {"minecraft:tall_grass", empty},
        {"minecraft:fletching_table", empty},
        {"minecraft:frogspawn", empty},
        {"minecraft:transparent", empty},
        {"minecraft:grass", empty},
        {"minecraft:colored_falling", empty},
        {"minecraft:hanging_roots", empty},
        {"minecraft:heavy_core", empty},
        {"minecraft:honey", empty},
        {"minecraft:ice", empty},
        {"minecraft:infested", empty},
        {"minecraft:jukebox", empty},
        {"minecraft:mangrove_roots", empty},
        {"minecraft:waterlily", empty},
        {"minecraft:magma", empty},
        {"minecraft:bonemealable_feature_placer", empty},
        {"minecraft:carpet", empty},
        {"minecraft:mud", empty},
        {"minecraft:mycelium", empty},
        {"minecraft:nether_sprouts", empty},
        {"minecraft:netherrack", empty},
        {"minecraft:powder_snow", empty},
        {"minecraft:powered", empty},
        {"minecraft:redstone_lamp", empty},
        {"minecraft:rooted_dirt", empty},
        {"minecraft:sculk", empty},
        {"minecraft:seagrass", empty},
        {"minecraft:slime", empty},
        {"minecraft:smithing_table", empty},
        {"minecraft:snow_layer", empty},
        {"minecraft:soul_fire", empty},
        {"minecraft:soul_sand", empty},
        {"minecraft:spawner", empty},
        {"minecraft:sponge", empty},
        {"minecraft:spore_blossom", empty},
        {"minecraft:structure_void", empty},
        {"minecraft:target", empty},
        {"minecraft:tinted_glass", empty},
        {"minecraft:waterlogged_transparent", empty},
        {"minecraft:wet_sponge", empty},
        {"minecraft:wither_rose", empty},
        {"minecraft:note", empty},
        {"minecraft:snowy_dirt", empty},
        {"minecraft:bush", empty},
        {"minecraft:cactus_flower", empty},
        {"minecraft:dry_vegetation", empty},
        {"minecraft:firefly_bush", empty},
        {"minecraft:lily_pad", empty},
        {"minecraft:nether_fungus", empty},
        {"minecraft:nether_roots", empty},
        {"minecraft:sand", empty},
        {"minecraft:short_dry_grass", empty},
        {"minecraft:tall_dry_grass", empty},
        {"minecraft:test_instance", empty},
    };
    return converters;
}

void writeJsonFile(const std::filesystem::path& path, const nlohmann::ordered_json& content) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open output JSON file: " + path.string());
    }
    out << content.dump(2);
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::filesystem::path dataDir = argc > 1 ? std::filesystem::path(argv[1]) : getDefaultDataDir();
    initMinecraftBlocks(dataDir);
    const auto& data = getMinecraftBlocks();

    const ConverterMap blockTypeConverters = buildConverterRegistry();
    assertBlockTypeConverters(blockTypeConverters, data.javaBlocks);

    const auto javaProps = getJavaBlockProperties(data.javaBlocks);
    const nlohmann::ordered_json blocksJ2B = createBlocksJ2B(data.javaBlocks, data.bedrockBlocks, blockTypeConverters);

    const std::filesystem::path mappingsRoot = dataDir.parent_path();
    const std::filesystem::path repoRoot = mappingsRoot.parent_path();
    writeJsonFile(repoRoot / "cli" / "data" / "blocksJ2B.json", blocksJ2B);
    writeJsonFile(repoRoot / "nbt-to-mcstructure" / "blocksJ2B.json", blocksJ2B);

    std::cout << "Java blocks: " << data.javaBlocks.size()
              << ", Java properties: " << javaProps.size()
              << ", Bedrock blocks: " << data.bedrockBlocks.data_items.size()
              << ", Generated blocksJ2B entries: " << blocksJ2B.size() << "\n";
    return 0;
}
