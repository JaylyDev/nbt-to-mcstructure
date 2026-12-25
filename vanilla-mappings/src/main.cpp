#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <nlohmann/json.hpp>

#include "BlockTypeConverters/AmethystCluster.h"
#include "BlockTypeConverters/Anvil.h"
#include "BlockTypeConverters/AttachedStem.h"
#include "BlockTypeConverters/Bamboo.h"
#include "BlockTypeConverters/Banner.h"
#include "BlockTypeConverters/Barrel.h"
#include "BlockTypeConverters/BaseClass.h"
#include "BlockTypeConverters/BaseCoralFan.h"
#include "BlockTypeConverters/Bed.h"
#include "BlockTypeConverters/Beehive.h"
#include "BlockTypeConverters/Beetroot.h"
#include "BlockTypeConverters/Bell.h"
#include "BlockTypeConverters/BigDripleaf.h"
#include "BlockTypeConverters/BigDripleafStem.h"
#include "BlockTypeConverters/BlastFurnace.h"
#include "BlockTypeConverters/BrewingStand.h"
#include "BlockTypeConverters/BrittleIce.h"
#include "BlockTypeConverters/Brushable.h"
#include "BlockTypeConverters/BubbleColumn.h"
#include "BlockTypeConverters/Button.h"
#include "BlockTypeConverters/Cactus.h"
#include "BlockTypeConverters/Cake.h"
#include "BlockTypeConverters/CalibratedSculkSensor.h"
#include "BlockTypeConverters/Campfire.h"
#include "BlockTypeConverters/Candle.h"
#include "BlockTypeConverters/CandleCake.h"
#include "BlockTypeConverters/Carrot.h"
#include "BlockTypeConverters/Cauldron.h"
#include "BlockTypeConverters/CaveVines.h"
#include "BlockTypeConverters/CaveVinesPlant.h"
#include "BlockTypeConverters/Chain.h"
#include "BlockTypeConverters/Chest.h"
#include "BlockTypeConverters/ChiseledBookShelf.h"
#include "BlockTypeConverters/ChorusFlower.h"
#include "BlockTypeConverters/Cocoa.h"
#include "BlockTypeConverters/Command.h"
#include "BlockTypeConverters/Comparator.h"
#include "BlockTypeConverters/Composter.h"
#include "BlockTypeConverters/CopperBulbBlock.h"
#include "BlockTypeConverters/CopperChest.h"
#include "BlockTypeConverters/CopperGolemStatue.h"
#include "BlockTypeConverters/CoralFan.h"
#include "BlockTypeConverters/CoralWallFan.h"
#include "BlockTypeConverters/Crafter.h"
#include "BlockTypeConverters/CreakingHeart.h"
#include "BlockTypeConverters/Crop.h"
#include "BlockTypeConverters/DaylightDetector.h"
#include "BlockTypeConverters/DecoratedPot.h"
#include "BlockTypeConverters/Dispenser.h"
#include "BlockTypeConverters/Door.h"
#include "BlockTypeConverters/DoublePlant.h"
#include "BlockTypeConverters/DriedGhast.h"
#include "BlockTypeConverters/Dropper.h"
#include "BlockTypeConverters/EndPortalFrame.h"
#include "BlockTypeConverters/EndRod.h"
#include "BlockTypeConverters/EnderChest.h"
#include "BlockTypeConverters/Farm.h"
#include "BlockTypeConverters/Farmland.h"
#include "BlockTypeConverters/FenceGate.h"
#include "BlockTypeConverters/Fire.h"
#include "BlockTypeConverters/FlowerBed.h"
#include "BlockTypeConverters/FlowerPot.h"
#include "BlockTypeConverters/FrostedIce.h"
#include "BlockTypeConverters/Furnace.h"
#include "BlockTypeConverters/GlazedTerracotta.h"
#include "BlockTypeConverters/GlowLichen.h"
#include "BlockTypeConverters/Grindstone.h"
#include "BlockTypeConverters/HangingMoss.h"
#include "BlockTypeConverters/Hay.h"
#include "BlockTypeConverters/Hopper.h"
#include "BlockTypeConverters/HugeMushroom.h"
#include "BlockTypeConverters/IceCrystal.h"
#include "BlockTypeConverters/Icicle.h"
#include "BlockTypeConverters/InfestedRotatedPillar.h"
#include "BlockTypeConverters/Jigsaw.h"
#include "BlockTypeConverters/Kelp.h"
#include "BlockTypeConverters/Ladder.h"
#include "BlockTypeConverters/Lantern.h"
#include "BlockTypeConverters/LeafLitter.h"
#include "BlockTypeConverters/Leaves.h"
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
#include "BlockTypeConverters/ParticleLeaves.h"
#include "BlockTypeConverters/PinkPetals.h"
#include "BlockTypeConverters/Pistons.h"
#include "BlockTypeConverters/PitcherCrop.h"
#include "BlockTypeConverters/PointedDripstone.h"
#include "BlockTypeConverters/Potato.h"
#include "BlockTypeConverters/PotentSulfur.h"
#include "BlockTypeConverters/PressurePlate.h"
#include "BlockTypeConverters/Pumpkin.h"
#include "BlockTypeConverters/Rails.h"
#include "BlockTypeConverters/RedstoneLamp.h"
#include "BlockTypeConverters/RedstoneOre.h"
#include "BlockTypeConverters/RedstoneTorch.h"
#include "BlockTypeConverters/RedstoneWire.h"
#include "BlockTypeConverters/Repeater.h"
#include "BlockTypeConverters/RespawnAnchor.h"
#include "BlockTypeConverters/RotatedPillar.h"
#include "BlockTypeConverters/Sapling.h"
#include "BlockTypeConverters/Scaffolding.h"
#include "BlockTypeConverters/SculkCatalyst.h"
#include "BlockTypeConverters/SculkSensor.h"
#include "BlockTypeConverters/SculkShrieker.h"
#include "BlockTypeConverters/SculkVein.h"
#include "BlockTypeConverters/SeaPickle.h"
#include "BlockTypeConverters/Shelf.h"
#include "BlockTypeConverters/ShelfMushroom.h"
#include "BlockTypeConverters/Signs.h"
#include "BlockTypeConverters/Skull.h"
#include "BlockTypeConverters/Slab.h"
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
#include "BlockTypeConverters/TintedParticleLeaves.h"
#include "BlockTypeConverters/Tnt.h"
#include "BlockTypeConverters/Torch.h"
#include "BlockTypeConverters/TorchflowerCrop.h"
#include "BlockTypeConverters/Trapdoor.h"
#include "BlockTypeConverters/TrappedChest.h"
#include "BlockTypeConverters/TrialSpawner.h"
#include "BlockTypeConverters/TripWireHook.h"
#include "BlockTypeConverters/Tripwire.h"
#include "BlockTypeConverters/TurtleEgg.h"
#include "BlockTypeConverters/TwistingVines.h"
#include "BlockTypeConverters/UntintedParticleLeaves.h"
#include "BlockTypeConverters/Vault.h"
#include "BlockTypeConverters/Vine.h"
#include "BlockTypeConverters/Wall.h"
#include "BlockTypeConverters/WallBanner.h"
#include "BlockTypeConverters/WeatheringCopperBar.h"
#include "BlockTypeConverters/WeatheringCopperBulb.h"
#include "BlockTypeConverters/WeatheringCopperChain.h"
#include "BlockTypeConverters/WeatheringCopperChest.h"
#include "BlockTypeConverters/WeatheringCopperDoor.h"
#include "BlockTypeConverters/WeatheringCopperGolemStatue.h"
#include "BlockTypeConverters/WeatheringCopperStair.h"
#include "BlockTypeConverters/WeatheringCopperTrapDoor.h"
#include "BlockTypeConverters/WeatheringLantern.h"
#include "BlockTypeConverters/WeatheringLightningRod.h"
#include "BlockTypeConverters/WeepingVines.h"
#include "BlockTypeConverters/WitherSkull.h"
#include "Data/JavaBlockTypes.h"
#include "Data/MinecraftBlocks.h"
#include "Data/SchemaJson.h"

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
    BedrockProperties sorted = props;
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });
    std::string out;
    for (const auto& [key, value] : sorted) {
        if (!out.empty()) {
            out += ",";
        }
        out += key + "=" + formatPropertyValue(value);
    }
    return out;
}

struct BlockJ2BEntry {
    int id;
    std::string javaKey;
    std::string bedrockVal;
};

std::vector<BlockJ2BEntry> createBlocksJ2B(
    const std::map<std::string, JavaBlock>& javaBlocks,
    const MojangBlocks& bedrockBlocks,
    const ConverterMap& blockTypeConverters
) {
    std::unordered_set<std::string> bedrockItemNames;
    bedrockItemNames.reserve(bedrockBlocks.data_items.size());
    for (const auto& item : bedrockBlocks.data_items) {
        bedrockItemNames.insert(item.name);
    }

    std::size_t totalStates = 0;
    for (const auto& [blockId, block] : javaBlocks) {
        totalStates += block.states.size();
    }

    std::vector<BlockJ2BEntry> entries;
    entries.reserve(totalStates);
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
            if (!bedrockItemNames.contains(bedrockBlock.name) && !getUnobtainableBlocks().contains(bedrockBlock.name)) {
                std::cerr << "[BlockJ2B] No bedrock block found for block id '" << blockId
                          << "' (" << blockType << ")\n";
                continue;
            }

            entries.push_back({
                state.id,
                blockId + "[" + formatJavaStateString(state.properties) + "]",
                bedrockBlock.name + "[" + formatBedrockStateString(bedrockBlock.properties) + "]",
            });
        }
    }

    std::sort(entries.begin(), entries.end(), [](const BlockJ2BEntry& a, const BlockJ2BEntry& b) {
        if (a.id != b.id) {
            return a.id < b.id;
        }
        return a.javaKey < b.javaKey;
    });

    return entries;
}

void appendJsonEscaped(std::string& out, std::string_view value) {
    static constexpr char kHex[] = "0123456789abcdef";
    const std::size_t startSize = out.size();
    std::size_t runStart = 0;

    for (std::size_t i = 0; i < value.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(value[i]);
        if (ch >= 0x20 && ch <= 0x7F && ch != '"' && ch != '\\') {
            continue;
        }
        if (i > runStart) {
            out.append(value.data() + runStart, i - runStart);
        }
        if (ch >= 0x80) {
            // Fall back to nlohmann::json for UTF-8 validation and escaping.
            out.resize(startSize);
            const std::string dumped = nlohmann::json(value).dump();
            out.append(dumped.data() + 1, dumped.size() - 2);
            return;
        }
        switch (ch) {
            case '"': out.append("\\\"", 2); break;
            case '\\': out.append("\\\\", 2); break;
            case '\b': out.append("\\b", 2); break;
            case '\f': out.append("\\f", 2); break;
            case '\n': out.append("\\n", 2); break;
            case '\r': out.append("\\r", 2); break;
            case '\t': out.append("\\t", 2); break;
            default: {
                const char buf[6] = {'\\', 'u', '0', '0', kHex[(ch >> 4) & 0x0F], kHex[ch & 0x0F]};
                out.append(buf, 6);
                break;
            }
        }
        runStart = i + 1;
    }

    if (runStart < value.size()) {
        out.append(value.data() + runStart, value.size() - runStart);
    }
}

std::string serializeBlocksJ2B(
    const std::vector<BlockJ2BEntry>& entries,
    const std::vector<std::size_t>& uniqueIndices
) {
    if (uniqueIndices.empty()) {
        return "{}";
    }

#ifdef _WIN32
    constexpr std::string_view kNewline = "\r\n";
#else
    constexpr std::string_view kNewline = "\n";
#endif

    std::size_t estimatedSize = 1 + kNewline.size() + 1;
    const std::size_t perEntryOverhead = 9 + kNewline.size();
    for (const std::size_t idx : uniqueIndices) {
        const auto& entry = entries[idx];
        estimatedSize += entry.javaKey.size() + entry.bedrockVal.size() + perEntryOverhead;
    }

    std::string out;
    out.reserve(estimatedSize);
    out.push_back('{');
    out.append(kNewline);

    for (std::size_t i = 0; i < uniqueIndices.size(); ++i) {
        const auto& entry = entries[uniqueIndices[i]];
        out.append("  \"", 3);
        appendJsonEscaped(out, entry.javaKey);
        out.append("\": \"", 4);
        appendJsonEscaped(out, entry.bedrockVal);
        out.push_back('"');
        if (i + 1 < uniqueIndices.size()) {
            out.push_back(',');
        }
        out.append(kNewline);
    }

    out.push_back('}');
    return out;
}

void assertBlockTypeConverters(const ConverterMap& converters, const std::map<std::string, JavaBlock>& javaBlocks) {
    const auto blockTypes = getJavaBlockTypes(javaBlocks);
    std::vector<std::string> missing;
    for (const auto& [blockType, info] : blockTypes) {
        if (!converters.contains(blockType)) {
            std::cerr << "[Registry] Block type converter '" << blockType
                      << "' is not registered in BlockTypeConverters map\n";
            missing.push_back(blockType);
        }
    }
    if (!missing.empty()) {
        throw std::runtime_error(
            "Missing " + std::to_string(missing.size()) + " block type converter(s), first: " + missing.front()
        );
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
        {"minecraft:redstone_lamp", std::make_shared<RedstoneLampTypeConverter>()},
        {"minecraft:redstone_ore", std::make_shared<RedstoneOreTypeConverter>()},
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
        {"minecraft:snow_layer", std::make_shared<SnowLayerTypeConverter>()},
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
        {"minecraft:rooted_dirt", empty},
        {"minecraft:sculk", empty},
        {"minecraft:seagrass", empty},
        {"minecraft:slime", empty},
        {"minecraft:smithing_table", empty},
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

nlohmann::ordered_json readOrderedJsonFile(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        throw std::runtime_error("Failed to open JSON file: " + path.string());
    }
    return nlohmann::ordered_json::parse(in);
}

void writeStringFile(const std::filesystem::path& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open output JSON file: " + path.string());
    }
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    if (!out.good()) {
        throw std::runtime_error("Failed to write output JSON file: " + path.string());
    }
}

void writeJsonFile(const std::filesystem::path& path, const nlohmann::ordered_json& content) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open output JSON file: " + path.string());
    }
    out << content.dump(2);
}

void updateVersionsFile(const std::filesystem::path& path, const nlohmann::ordered_json& sourceVersions) {
    nlohmann::ordered_json versions = std::filesystem::exists(path)
        ? readOrderedJsonFile(path)
        : nlohmann::ordered_json::object();
    versions["blocksJ2B"] = sourceVersions.at("bedrock");
    for (const char* key : {"bedrock", "bedrock_tag", "java", "java_definitions"}) {
        if (sourceVersions.contains(key)) {
            versions[key] = sourceVersions.at(key);
        }
    }
    writeJsonFile(path, versions);
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::filesystem::path dataDir = argc > 1 ? std::filesystem::path(argv[1]) : getDefaultDataDir();
    initMinecraftBlocks(dataDir);
    const auto& data = getMinecraftBlocks();

    const ConverterMap blockTypeConverters = buildConverterRegistry();
    assertBlockTypeConverters(blockTypeConverters, data.javaBlocks);

    const auto javaProps = getJavaBlockProperties(data.javaBlocks);
    const std::vector<BlockJ2BEntry> entries = createBlocksJ2B(data.javaBlocks, data.bedrockBlocks, blockTypeConverters);

    // Match nlohmann::ordered_map::operator[]: first insertion position wins, last value wins.
    std::vector<std::size_t> uniqueIndices;
    uniqueIndices.reserve(entries.size());
    std::unordered_map<std::string_view, std::size_t> keyToOutputPos;
    keyToOutputPos.reserve(entries.size());
    for (std::size_t i = 0; i < entries.size(); ++i) {
        const auto [it, inserted] = keyToOutputPos.emplace(entries[i].javaKey, uniqueIndices.size());
        if (inserted) {
            uniqueIndices.push_back(i);
        } else {
            uniqueIndices[it->second] = i;
        }
    }

    const std::string blocksJ2BJson = serializeBlocksJ2B(entries, uniqueIndices);

#ifdef VANILLA_MAPPINGS_DIR
    const std::filesystem::path mappingsRoot(VANILLA_MAPPINGS_DIR);
#else
    const std::filesystem::path mappingsRoot = dataDir.parent_path();
#endif
    const std::filesystem::path repoRoot = mappingsRoot.parent_path();
    writeStringFile(repoRoot / "cli" / "data" / "blocksJ2B.json", blocksJ2BJson);
    writeStringFile(repoRoot / "nbt-to-mcstructure" / "blocksJ2B.json", blocksJ2BJson);

    const std::filesystem::path stampPath = dataDir / ".versions-stamp.json";
    const std::filesystem::path cliVersionsPath = repoRoot / "cli" / "data" / "versions.json";
    const nlohmann::ordered_json sourceVersions = std::filesystem::exists(stampPath)
        ? readOrderedJsonFile(stampPath)
        : readOrderedJsonFile(cliVersionsPath);
    if (sourceVersions.contains("bedrock")) {
        updateVersionsFile(cliVersionsPath, sourceVersions);
        updateVersionsFile(repoRoot / "nbt-to-mcstructure" / "versions.json", sourceVersions);
    }

    std::cout << "Java blocks: " << data.javaBlocks.size()
              << ", Java properties: " << javaProps.size()
              << ", Bedrock blocks: " << data.bedrockBlocks.data_items.size()
              << ", Generated blocksJ2B entries: " << uniqueIndices.size() << "\n";
    return 0;
}
