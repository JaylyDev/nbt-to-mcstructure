from time import time
import os
import json, re
import warnings
from pynbt import (
    NBTFile,
    TAG_Compound,
    TAG_Int,
    TAG_List,
    TAG_String,
    TAG_Byte,
    TAG_Short,
    TAG_Float,
    TAG_Long,
)
from progress_bar import track
from structure_v1 import build_structure as build_v1_structure
from structure_v2 import build_structure as build_v2_structure

script_dir = os.path.dirname(os.path.abspath(__file__))

# config.json sits next to this script and differs between the CLI and the Regolith filter
with open(os.path.join(script_dir, "config.json"), "r") as f:
    config = json.load(f)
data_dir = os.path.join(script_dir, config["data_path"])

# Construct full paths to your files
blocksj2b_path = os.path.join(data_dir, "blocksJ2B.json")
bedsj2b_path = os.path.join(data_dir, "bedsJ2B.json")
skullj2b_path = os.path.join(data_dir, "skullJ2B.json")
blockstates_path = os.path.join(data_dir, "blockstates.json")

# Load JSON files
with open(blocksj2b_path, "r") as f:
    blocksj2b = json.load(f)

with open(bedsj2b_path, "r") as f:
    bedsj2b = json.load(f)

with open(skullj2b_path, "r") as f:
    skullj2b = json.load(f)

with open(blockstates_path, "r") as f:
    blockstates = json.load(f)

MC_VERSION = "1.26.70.26"
DEFAULT_FORMAT_VERSION = 2

def getItems(items):
    itemsList = []

    for index in range(len(items)):
        itemsList.append(
            {
                "Count": TAG_Byte(items[index].get("count", items[index].get("Count")).value),
                "Damage": TAG_Short(0),
                "Name": TAG_String(items[index].get("id").value),
                "Slot": TAG_Byte(items[index].get("Slot").value),
                "WasPickedUp": TAG_Byte(0),
            }
        )

    return itemsList

def createDefaultBlockEntity(block, id):
    return TAG_Compound(
        {
            "block_entity_data": TAG_Compound(
                {
                    "id": TAG_String(id),
                    "isMovable": TAG_Byte(1),
                    "x": block["pos"][0],
                    "y": block["pos"][1],
                    "z": block["pos"][2],
                }
            )
        }
    )

def getCustomName(custom_name):
    """Reads the plain text of a Java CustomName, stored as JSON text or an NBT text component.
    @param custom_name Java CustomName tag.
    """
    if isinstance(custom_name, TAG_Compound):
        return custom_name["text"].value if "text" in custom_name else ""
    try:
        text = json.loads(custom_name.value)
    except json.JSONDecodeError:
        return custom_name.value
    if isinstance(text, dict):
        return text.get("text", "")
    return text if isinstance(text, str) else custom_name.value

def getVersion(versionString: str) -> int:
    if not isinstance(versionString, str):
        raise ValueError(f"Invalid structure_version '{versionString}': expected 'major.minor.patch.revision'.")
    parts = [int(part) for part in versionString.split(".")]
    if len(parts) != 4 or any(not 0 <= part <= 255 for part in parts):
        raise ValueError(f"Invalid structure_version '{versionString}': expected 'major.minor.patch.revision' with values between 0 and 255.")
    return (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8) | parts[3]

def getStructureBlockIndex(distY, distZ, x, y, z):
    return ((distY * distZ) * x) + ((distZ) * y) + z

def getDynamicBlockIdentifier(blockobject):
    baseidentifier = "minecraft:air"
    stateslist = {
        # {name: 'direction', value: '0'}
    }

    if "name" in blockobject:
        # Bedrock palette object
        baseidentifier = blockobject["name"].value
        for statename in blockobject["states"].value:
            state = blockobject["states"].value[statename]
            stateslist[statename] = state.value

    elif "Name" in blockobject:
        # Java palette object
        baseidentifier = blockobject["Name"].value
        if "Properties" in blockobject:
            for statename in blockobject["Properties"].value:
                state = blockobject["Properties"].value[statename]
                stateslist[statename] = state.value

    else:  # Unrecognizable palette object.
        return

    # Create dynamic properties list
    properties = []
    for statename in sorted(stateslist):
        properties.append(statename + "=" + stateslist[statename])

    return baseidentifier + "[" + ",".join(properties) + "]"

def getBlockObject(dynamicblockid: str, format="bedrock", structure_version: str = MC_VERSION):
    baseidentifier = dynamicblockid.split("[")[0]
    properties = dynamicblockid.split("[")[1].replace("]", "") if "[" in dynamicblockid else ""
    if properties:
        properties = properties.split(",")
    else:
        properties = []

    stateslist = {}
    for property in properties:
        stateslist[property.split("=")[0]] = property.split("=")[1]

    if format == "java":
        object = {"Properties": TAG_Compound({}), "Name": TAG_String(baseidentifier)}
        for statename in stateslist:
            object["Properties"].value[statename] = TAG_String(stateslist[statename])

        if len(object["Properties"].value) == 0:
            object.pop("Properties")

        return object
    else:
        object = {
            "name": TAG_String(baseidentifier),
            "states": TAG_Compound({}),
            "version": TAG_Int(getVersion(structure_version)),
        }

        for statename in stateslist:
            # Find bedrock edition state type
            statevalue = stateslist[statename]
            statetype = blockstates[statename]["type"]
            validValues = blockstates[statename]["values"]

            if statetype == "bool" and statevalue == "true":
                object["states"].value[statename] = TAG_Byte(1)
            elif statetype == "bool" and statevalue == "false":
                object["states"].value[statename] = TAG_Byte(0)
            elif statetype == "int" and int(statevalue) in validValues:
                object["states"].value[statename] = TAG_Int(int(statevalue))
            elif statetype == "string" and statevalue in validValues:
                object["states"].value[statename] = TAG_String(statevalue)
            else:
                warnings.warn(f"State name {statename} with value {statevalue} is not a valid state for {baseidentifier}. Valid values: {validValues}.")
        return object

def is_custom_block(block_id: str) -> bool:
    ns, sep, name = block_id.partition(":")
    return bool(sep and ns and name and ns != "minecraft")

def getCustomBlockObject(blockobject: TAG_Compound, structure_version: str = MC_VERSION) -> dict:
    states = {}
    for name, tag in blockobject.get("Properties", {}).items():
        val = tag.value
        if val in ("true", "false"):
            states[name] = TAG_Byte(int(val == "true"))
        elif re.fullmatch(r"0|-?[1-9]\d*", val) and -2147483648 <= int(val) <= 2147483647:
            states[name] = TAG_Int(int(val))
        else:
            states[name] = TAG_String(val)
    return {
        "name": TAG_String(blockobject["Name"].value),
        "states": TAG_Compound(states),
        "version": TAG_Int(getVersion(structure_version)),
    }

def javaToBedrock(
    structure: NBTFile,
    structure_id: str,
    block_mapping: dict,
    format_version: int = DEFAULT_FORMAT_VERSION,
    structure_version: str = MC_VERSION,
    compression: bool = True,
    custom_blocks: bool = False,
):
    if isinstance(format_version, bool) or format_version not in (1, 2):
        raise ValueError(f"Unsupported format_version '{format_version}': expected 1 or 2.")
    getVersion(structure_version)

    blocks: TAG_List = structure["blocks"].value
    palette: TAG_List = structure["palette"].value
    oldsize: TAG_List = structure["size"].value
    entities: TAG_List = structure["entities"].value
    size: int = oldsize[0].value * oldsize[1].value * oldsize[2].value

    newBlocks = []
    newBlocks2 = []
    newPalette = []
    # Mapping from linear block index -> original Java block object (with pos + nbt)
    # This lets us recover the exact block (and its unique position) later when
    # generating Block Entity NBT, instead of heuristically searching by palette 'state'.
    original_blocks_by_index = {}

    # new blocks
    startTime = time()
    for i in track(sequence=range(size), description="[green]Allocating Items"):
        newBlocks.append(-1)
        newBlocks2.append(-1)
    print(
        f"Finished allocating empty blocks in {round((time() - startTime) * 1000, 2)} ms"
    )

    # applying blocks
    startTime = time()
    applyWaterloggedBlock = False
    for block in track(sequence=blocks, description="[green]Applying Blocks"):
        pos = block["pos"].value

        index = getStructureBlockIndex(
            oldsize[1].value, oldsize[2].value, pos[0].value, pos[1].value, pos[2].value
        )
        newBlocks[index] = block["state"].value        
        blockobject = palette[block["state"].value]

        # Store exact block reference for later block entity resolution
        original_blocks_by_index[index] = block

        # Apply waterlogged block operation (waterlogged block is appended to pallete list last)
        if "Properties" in blockobject and "waterlogged" in blockobject["Properties"] and blockobject["Properties"]["waterlogged"].value == "true":
            newBlocks2[index] = len(palette)
            applyWaterloggedBlock = True

    print(f"Finished applying blocks in {round((time() - startTime) * 1000, 2)} ms")

    # applying palette
    startTime = time()
    palette_map = []
    unmapped_blocks: dict[str, None] = {}
    for i in track(sequence=palette, description="[green]Applying Palette"):
        blockId = getDynamicBlockIdentifier(i)
        baseBlockId = blockId.split("[")[0]  # Get the base block identifier

        # Check for exact match in custom mapping (with brackets)
        if blockId in block_mapping:
            mapped_id = block_mapping[blockId]
            newPalette.append(getBlockObject(mapped_id, "bedrock", structure_version))
        # Check for base identifier match in custom mapping (ignore brackets)
        elif baseBlockId in block_mapping:
            mapped_id = block_mapping[baseBlockId]
            newPalette.append(getBlockObject(mapped_id, "bedrock", structure_version))
        # Fallback to default mapping
        elif blockId in blocksj2b:
            javaId = blocksj2b[blockId]
            newPalette.append(getBlockObject(javaId, "bedrock", structure_version))
        elif custom_blocks and is_custom_block(baseBlockId):
            newPalette.append(getCustomBlockObject(i, structure_version))
        # Leave unmapped blocks unassigned (-1)
        else:
            unmapped_blocks[blockId] = None
            palette_map.append(-1)
            continue
        palette_map.append(len(newPalette) - 1)

    if len(newPalette) != len(palette):
        water_idx = len(newPalette)
        newBlocks = [palette_map[s] if s != -1 else -1 for s in newBlocks]
        newBlocks2 = [water_idx if s != -1 and newBlocks[idx] != -1 else -1 for idx, s in enumerate(newBlocks2)]
        applyWaterloggedBlock = any(s != -1 for s in newBlocks2)

    if applyWaterloggedBlock:
        newPalette.append(getBlockObject("minecraft:water[liquid_depth=0]", "bedrock", structure_version))
    print(f"Finished applying palette in {round((time() - startTime) * 1000, 2)} ms")

    startTime = time()
    block_position_data = {}

    for index, entry in enumerate(track(newBlocks,description="[green]Applying block entity")):
        if entry != -1:
            # Retrieve the exact original Java block for this linear index.
            # Previous implementation used checkEntry(blocks, entry) which returns the FIRST block whose palette state index matches.
            # That caused duplicate reported positions for different linear indices when multiple blocks shared the same palette state.
            block = original_blocks_by_index.get(index)
            if block is None:
                # Should not happen; log diagnostic info and skip.
                warnings.warn(f"No original block found at linear index {index} (palette state {entry})")
                continue
            match newPalette[entry]["name"].value:
                case "minecraft:bed":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "Bed"
                    )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {"color": TAG_Byte(bedsj2b[palette[block["state"].value]["Name"].value])}
                    )
                    continue
                case "minecraft:brewing_stand":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "BrewingStand"
                    )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "CookTime": TAG_Short(block["nbt"]["BrewTime"].value),
                            "Items": TAG_List(
                                TAG_Compound, getItems(block["nbt"]["Items"])
                            ),
                        }
                    )
                    continue
                case "minecraft:chest" | "minecraft:trapped_chest" | "minecraft:barrel":
                    if newPalette[entry]["name"].value == "minecraft:barrel":
                        block_position_data[str(index)] = createDefaultBlockEntity(
                            block, "Barrel"
                        )
                    else:
                        block_position_data[str(index)] = createDefaultBlockEntity(
                            block, "Chest"
                        )

                    block_position_data[str(index)]["block_entity_data"].update(
                        {"Findable": TAG_Byte(0)}
                    )

                    if "LootTable" in block["nbt"]:
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "LootTable": TAG_String(
                                    f"loot_tables/{block['nbt']['LootTable'].value[10:]}.json"
                                )
                            }
                        )
                    else:
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "Items": TAG_List(
                                    TAG_Compound, getItems(block["nbt"]["Items"])
                                )
                            }
                        )
                    continue
                case "minecraft:command_block" | "minecraft:repeating_command_block" | "minecraft:chain_command_block":
                    nbt = block["nbt"]
                    # Bedrock LPCommandMode: 0 impulse, 1 repeating, 2 chain
                    command_mode = ["minecraft:command_block", "minecraft:repeating_command_block", "minecraft:chain_command_block"].index(newPalette[entry]["name"].value)
                    auto = nbt["auto"].value if "auto" in nbt else 0
                    conditional = newPalette[entry]["states"]["conditional_bit"].value
                    custom_name = getCustomName(nbt["CustomName"]) if "CustomName" in nbt else ""
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "CommandBlock"
                    )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "Command": TAG_String(nbt["Command"].value if "Command" in nbt else ""),
                            "CustomName": TAG_String("" if custom_name == "@" else custom_name),
                            "ExecuteOnFirstTick": TAG_Byte(1),
                            "LPCommandMode": TAG_Int(command_mode),
                            "LPCondionalMode": TAG_Byte(conditional),
                            "LPRedstoneMode": TAG_Byte(1 - auto),
                            "LastExecution": TAG_Long(0),
                            "LastOutput": TAG_String(""),
                            "LastOutputParams": TAG_List(TAG_String, []),
                            "SuccessCount": TAG_Int(nbt["SuccessCount"].value if "SuccessCount" in nbt else 0),
                            "TickDelay": TAG_Int(0),
                            "TrackOutput": TAG_Byte(nbt["TrackOutput"].value if "TrackOutput" in nbt else 1),
                            "Version": TAG_Int(46),
                            "auto": TAG_Byte(auto),
                            "conditionMet": TAG_Byte(nbt["conditionMet"].value if "conditionMet" in nbt else 0),
                            "conditionalMode": TAG_Byte(conditional),
                            "powered": TAG_Byte(nbt["powered"].value if "powered" in nbt else 0),
                        }
                    )
                    # Bedrock only starts ticking a loaded command block when it has a scheduled tick
                    if command_mode != 2 and auto == 1:
                        block_position_data[str(index)]["tick_queue_data"] = TAG_List(
                            TAG_Compound, [TAG_Compound({"tick_delay": TAG_Int(1)})]
                        )
                    continue
                case "minecraft:comparator":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "Comparator"
                    )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {"OutputSignal": TAG_Int(block["nbt"]["OutputSignal"].value)}
                    )
                    continue
                case "minecraft:flower_pot":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "FlowerPot"
                    )
                    if "azalea" in palette[block["state"].value]["Name"].value:
                        potted_plant = palette[block["state"].value]["Name"].value[17:-5]
                    else:
                        potted_plant = palette[block["state"].value]["Name"].value[17:]
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "PlantBlock": TAG_Compound(
                                {"name": TAG_String(f"minecraft:{potted_plant}")}
                            )
                        }
                    )
                    continue
                case "minecraft:furnace" | "minecraft:lit_furnace" | "minecraft:blast_furnace" | "minecraft:lit_blast_furnace" | "minecraft:smoker" | "minecraft:lit_smoker":
                    if newPalette[entry]["name"].value in ["minecraft:furnace", "minecraft:lit_furnace"]:
                        block_position_data[str(index)] = createDefaultBlockEntity(
                            block, "Furnace"
                        )
                    elif newPalette[entry]["name"].value in ["minecraft:blast_furnace", "minecraft:lit_blast_furnace"]:
                        block_position_data[str(index)] = createDefaultBlockEntity(
                            block, "BlastFurnace"
                        )
                    else:
                        block_position_data[str(index)] = createDefaultBlockEntity(
                            block, "Smoker"
                        )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "BurnTime": TAG_Short(block["nbt"].get("lit_time_remaining",block["nbt"].get("BurnTime")).value),
                            "CookTime": TAG_Short(block["nbt"].get("cooking_time_spent",block["nbt"].get("CookTime")).value),
                            "BurnDuration": TAG_Short(
                                block["nbt"].get("lit_total_time",block["nbt"].get("CookTimeTotal")).value
                            ),
                            "Items": TAG_List(
                                TAG_Compound, getItems(block["nbt"]["Items"])
                            ),
                        }
                    )
                    continue
                case "minecraft:standing_banner" | "minecraft:wall_banner":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "Banner"
                    )
                    patterns_data = {"Patterns": []}
                    if "patterns" in block["nbt"]:
                        for pattern in block["nbt"]["patterns"]:
                            pattern_data = {
                                "Color": TAG_Int(banner_color(pattern["color"].value)),
                                "Pattern": TAG_String(banner_pattern(pattern["pattern"].value))
                            }
                            patterns_data["Patterns"].append(pattern_data)
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "Base": TAG_Int(banner_base(palette[block["state"].value]["Name"].value)),
                            "Patterns": TAG_List(TAG_Compound, patterns_data["Patterns"]),
                            "Type": TAG_Int(0),
                            "id": TAG_String("Banner"),
                            "isMoveable": TAG_Byte(1)
                        }
                    )
                case "minecraft:jigsaw":
                    # NOTE: We intentionally DO NOT call checkEntry() here. Earlier in the loop we
                    # stored the exact Java block reference for this linear index inside
                    # original_blocks_by_index and retrieved it into the local variable `block`.
                    # Re‑querying by palette state (old behaviour) returns the FIRST block sharing
                    # that palette entry, producing duplicated / wrong source positions in logs and
                    # incorrect NBT data assignment. Using the precise `block` preserves the unique
                    # coordinates for every jigsaw.
                    if block is None:
                        # Extremely unlikely, but guard to avoid crashes and aid diagnostics.
                        continue
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "JigsawBlock"
                    )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "name": TAG_String(block["nbt"]["name"].value),
                            "target": TAG_String(block["nbt"]["target"].value),
                            "final_state": TAG_String(
                                block["nbt"]["final_state"].value
                            ),
                            "joint": TAG_String(block["nbt"]["joint"].value),
                        }
                    )
                    if ("selection_priority" in block["nbt"]):
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "selection_priority": TAG_Int(
                                    block["nbt"]["selection_priority"].value
                                ),
                            }
                        )
                    else:
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "selection_priority": TAG_Int(0),
                            }
                        )

                    if ("placement_priority" in block["nbt"]):
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "placement_priority": TAG_Int(
                                    block["nbt"]["placement_priority"].value
                                ),
                            }
                        )
                    else:
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "placement_priority": TAG_Int(0),
                            }
                        )

                    if "pool" in block["nbt"]:
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "target_pool": TAG_String(
                                    block["nbt"]["pool"].value
                                ),
                            }
                        )
                    continue
                case "minecraft:mob_spawner":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "MobSpawner"
                    )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "EntityIdentifier": TAG_String(
                                block["nbt"]["SpawnData"]["entity"]["id"].value if "entity" in block["nbt"]["SpawnData"] and "id" in block["nbt"]["SpawnData"]["entity"] else ""
                            ),
                            "Delay": TAG_Short(block["nbt"]["Delay"].value),
                            "MinSpawnDelay": TAG_Short(
                                block["nbt"]["MinSpawnDelay"].value
                            ),
                            "MaxSpawnDelay": TAG_Short(
                                block["nbt"]["MaxSpawnDelay"].value
                            ),
                            "SpawnCount": TAG_Short(block["nbt"]["SpawnCount"].value),
                            "MaxNearbyEntities": TAG_Short(
                                block["nbt"]["MaxNearbyEntities"].value
                            ),
                            "RequiredPlayerRange": TAG_Short(
                                block["nbt"]["RequiredPlayerRange"].value
                            ),
                            "SpawnRange": TAG_Short(block["nbt"]["SpawnRange"].value),
                        }
                    )
                    continue
                case "minecraft:skeleton_skull" | "minecraft:wither_skeleton_skull" | "minecraft:zombie_head" | "minecraft:player_head" | "minecraft:creeper_head" | "minecraft:dragon_head" | "minecraft:piglin_head":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "Skull"
                    )
                    try:
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "Rotation": TAG_Float(
                                    float(palette[block["state"].value]["Properties"]["rotation"].value) * 22.5
                                ),
                                "SkullType": TAG_Byte(-1
                                    # skullj2b[palette[entry]["Name"].value]
                                ),
                            }
                        )
                    except:
                        block_position_data[str(index)]["block_entity_data"].update(
                            {
                                "SkullType": TAG_Byte(-1
                                    # skullj2b[palette[entry]["Name"].value]
                                ),
                            }
                        )
                    
                    continue
                case "minecraft:structure_block":
                    block_position_data[str(index)] = createDefaultBlockEntity(
                        block, "StructureBlock"
                    )
                    block_position_data[str(index)]["block_entity_data"].update(
                        {
                            "structureName": TAG_String(block["nbt"]["name"].value),
                            "xStructureOffset": TAG_Int(block["nbt"]["posX"].value),
                            "yStructureOffset": TAG_Int(block["nbt"]["posY"].value),
                            "zStructureOffset": TAG_Int(block["nbt"]["posZ"].value),
                            "xStructureSize": TAG_Int(block["nbt"]["sizeX"].value),
                            "yStructureSize": TAG_Int(block["nbt"]["sizeY"].value),
                            "zStructureSize": TAG_Int(block["nbt"]["sizeZ"].value),
                        }
                    )
                    continue
                case _:
                    block_nbt = block.get("nbt")
                    if custom_blocks and is_custom_block(newPalette[entry]["name"].value) and block_nbt:
                        be_id = block_nbt["id"].value if "id" in block_nbt else newPalette[entry]["name"].value
                        block_position_data[str(index)] = createDefaultBlockEntity(block, be_id)
                        block_position_data[str(index)]["block_entity_data"].update(
                            {k: v for k, v in block_nbt.items() if k not in ("x", "y", "z")}
                        )
                    continue
    print(f"Finished applying block entity in {round((time() - startTime) * 1000, 2)} ms")
    if unmapped_blocks:
        warnings.warn(f"Structure '{structure_id}' has {len(unmapped_blocks)} unmapped block(s) left unassigned (-1): {', '.join(unmapped_blocks)}")
    if format_version == 1:
        return build_v1_structure(
            oldsize, newBlocks, newBlocks2, newPalette, block_position_data, []
        )
    return build_v2_structure(
        oldsize,
        newBlocks,
        newBlocks2 if applyWaterloggedBlock else None,
        newPalette,
        block_position_data,
        [],
        compression,
    )
def banner_pattern(pattern):
    match pattern:
        case "minecraft:square_bottom_left":
            return "bl"
        case "minecraft:square_bottom_right":
            return "br"
        case "minecraft:square_top_left":
            return "tl"
        case "minecraft:square_top_right":
            return "tr"
        case "minecraft:stripe_bottom":
            return "bs"
        case "minecraft:stripe_top":
            return "ts"
        case "minecraft:stripe_left":
            return "vh"
        case "minecraft:stripe_right":
            return "vhr"
        case "minecraft:stripe_center":
            return "cs"
        case "minecraft:stripe_middle":
            return "ms"
        case "minecraft:stripe_downright":
            return "drs"
        case "minecraft:stripe_downleft":
            return "dls"
        case "minecraft:small_stripes":
            return "ss"
        case "minecraft:cross":
            return "cr"
        case "minecraft:straight_cross":
            return "sc"
        case "minecraft:circle":
            return "mc"
        case "minecraft:rhombus":
            return "mr"
        case "minecraft:border":
            return "bo"
        case "minecraft:triangle_bottom":
            return "bt"
        case "minecraft:triangle_top":
            return "tt"
        case "minecraft:triangles_bottom":
            return "bts"
        case "minecraft:triangles_top":
            return "tts"
        case "minecraft:half_horizontal_bottom":
            return "hhb"
        case "minecraft:half_horizontal":
            return "hh"
        case "minecraft:diagonal_left":
            return "ld"
        case "minecraft:diagonal_up_right":
            return "rd"
        case "minecraft:diagonal_up_left":
            return "lud"
        case "minecraft:diagonal_right":
            return "rud"
        case "minecraft:gradient_up":
            return "gru"
        case "minecraft:gradient":
            return "gra"
        case "minecraft:half_vertical":
            return "vh"
        case "minecraft:half_vertical_right":
            return "vhr"
        

def banner_color(color):
    match color:
        case "white":
            return 15
        case "light_gray":
            return 7
        case "gray":
            return 8
        case "black":
            return 0
        case "brown":
            return 3
        case "red":
            return 1
        case "orange":
            return 14
        case "yellow":
            return 11
        case "lime":
            return 10
        case "green":
            return 2
        case "cyan":
            return 6
        case "light_blue":
            return 12
        case "blue":
            return 4
        case "purple":
            return 5
        case "magenta":
            return 13
        case "pink":
            return 9

def banner_base(banner):
    match banner:
        case "minecraft:white_banner" |  "minecraft:white_wall_banner":
            return 15
        case "minecraft:light_gray_banner" |  "minecraft:light_gray_wall_banner":
            return 7
        case "minecraft:gray_banner" |  "minecraft:gray_wall_banner":
            return 8
        case "minecraft:black_banner" |  "minecraft:black_wall_banner":
            return 0
        case "minecraft:brown_banner" |  "minecraft:brown_wall_banner":
            return 3
        case "minecraft:red_banner" |  "minecraft:red_wall_banner":
            return 1
        case "minecraft:orange_banner" |  "minecraft:orange_wall_banner":
            return 14
        case "minecraft:yellow_banner" |  "minecraft:yellow_wall_banner":
            return 11
        case "minecraft:lime_banner" |  "minecraft:lime_wall_banner":
            return 10
        case "minecraft:green_banner" |  "minecraft:green_wall_banner":
            return 2
        case "minecraft:cyan_banner" |  "minecraft:cyan_wall_banner":
            return 6
        case "minecraft:light_blue_banner" |  "minecraft:light_blue_wall_banner":
            return 12
        case "minecraft:blue_banner" |  "minecraft:blue_wall_banner":
            return 4
        case "minecraft:purple_banner" |  "minecraft:purple_wall_banner":
            return 5
        case "minecraft:magenta_banner" |  "minecraft:magenta_wall_banner":
            return 13
        case "minecraft:pink_banner" |  "minecraft:pink_wall_banner":
            return 9