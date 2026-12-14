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
from items import convert_items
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

CHEST_BLOCK_IDS = frozenset({
    "minecraft:chest",
    "minecraft:trapped_chest",
    "minecraft:copper_chest",
    "minecraft:exposed_copper_chest",
    "minecraft:weathered_copper_chest",
    "minecraft:oxidized_copper_chest",
    "minecraft:waxed_copper_chest",
    "minecraft:waxed_exposed_copper_chest",
    "minecraft:waxed_weathered_copper_chest",
    "minecraft:waxed_oxidized_copper_chest",
})

DOUBLE_CHEST_RIGHT_OFFSET = {
    "north": (1, 0),
    "east": (0, 1),
    "south": (-1, 0),
    "west": (0, -1),
}

TEXT_COLOR_CODES = {
    "black": "0",
    "dark_blue": "1",
    "dark_green": "2",
    "dark_aqua": "3",
    "dark_red": "4",
    "dark_purple": "5",
    "gold": "6",
    "gray": "7",
    "dark_gray": "8",
    "blue": "9",
    "green": "a",
    "aqua": "b",
    "red": "c",
    "light_purple": "d",
    "yellow": "e",
    "white": "f",
}

def getItems(items, structure_version: str = MC_VERSION, unmapped_items: dict[str, None] | None = None):
    return convert_items(
        items,
        lambda block_str: getBlockObject(block_str, "bedrock", structure_version),
        unmapped_items=unmapped_items,
    )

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

def _format_text_component(component) -> str:
    """Convert a parsed Java text component (str, list, or dict/TAG_Compound) to Bedrock section-sign text.
    @param component Java text component value.
    """
    if isinstance(component, str):
        return component
    if isinstance(component, TAG_String):
        return component.value
    if isinstance(component, (list, TAG_List)):
        return "".join(_format_text_component(item) for item in component)
    if not isinstance(component, (dict, TAG_Compound)):
        return str(component)

    def _val(key, default=None):
        entry = component.get(key, default)
        return entry.value if hasattr(entry, "value") else entry

    codes = []
    color = _val("color")
    if isinstance(color, str) and color in TEXT_COLOR_CODES:
        codes.append("§" + TEXT_COLOR_CODES[color])
    if _val("obfuscated"):
        codes.append("§k")
    if _val("bold"):
        codes.append("§l")
    if _val("italic"):
        codes.append("§o")

    text = _val("text")
    if text is None:
        text = _val("", "")
    result = "".join(codes) + str(text)
    extra = component.get("extra")
    if extra is not None:
        result += _format_text_component(extra)
    return result


def getCustomName(custom_name):
    """Reads a Java CustomName (JSON text, NBT text component, or plain string) as Bedrock text.
    @param custom_name Java CustomName tag.
    """
    if isinstance(custom_name, (TAG_Compound, TAG_List)):
        return _format_text_component(custom_name)
    try:
        parsed = json.loads(custom_name.value)
    except json.JSONDecodeError:
        return custom_name.value
    if isinstance(parsed, (dict, list)):
        return _format_text_component(parsed)
    return parsed if isinstance(parsed, str) else custom_name.value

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

    elif "Name" in blockobject or "id" in blockobject:
        # Java palette object (legacy Name/Properties or 26.4+ id/properties)
        baseidentifier = (blockobject["Name"] if "Name" in blockobject else blockobject["id"]).value
        props = blockobject.get("Properties", blockobject.get("properties"))
        if props is not None:
            for statename in props.value:
                state = props.value[statename]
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

def _java_palette_props(blockobject: TAG_Compound) -> dict[str, str]:
    props = blockobject.get("Properties", blockobject.get("properties"))
    if props is None:
        return {}
    return {k: v.value for k, v in props.items()}


def getCustomBlockObject(blockobject: TAG_Compound, structure_version: str = MC_VERSION) -> dict:
    states = {}
    for name, val in _java_palette_props(blockobject).items():
        if val in ("true", "false"):
            states[name] = TAG_Byte(int(val == "true"))
        elif re.fullmatch(r"0|-?[1-9]\d*", val) and -2147483648 <= int(val) <= 2147483647:
            states[name] = TAG_Int(int(val))
        else:
            states[name] = TAG_String(val)
    block_name = (blockobject["Name"] if "Name" in blockobject else blockobject["id"]).value
    return {
        "name": TAG_String(block_name),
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
        props = blockobject.get("Properties", blockobject.get("properties"))
        if props is not None and "waterlogged" in props and props["waterlogged"].value == "true":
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
    unmapped_items: dict[str, None] = {}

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
                                TAG_Compound, getItems(block["nbt"]["Items"], structure_version, unmapped_items)
                            ),
                        }
                    )
                    continue
                case block_name if block_name in CHEST_BLOCK_IDS or block_name == "minecraft:barrel":
                    be_id = "Barrel" if block_name == "minecraft:barrel" else "Chest"
                    block_position_data[str(index)] = createDefaultBlockEntity(block, be_id)
                    be_data = block_position_data[str(index)]["block_entity_data"]
                    be_data.update({
                        "BlockEntityVersion": TAG_Int(0),
                        "Findable": TAG_Byte(0),
                    })
                    block_nbt = block.get("nbt") or {}

                    partner_nbt = None
                    paired = False
                    pairlead = None
                    if block_name in CHEST_BLOCK_IDS:
                        props = _java_palette_props(palette[block["state"].value])
                        chest_type = props.get("type", "single")
                        facing = props.get("facing")
                        if chest_type in ("left", "right") and facing in DOUBLE_CHEST_RIGHT_OFFSET:
                            dx, dz = DOUBLE_CHEST_RIGHT_OFFSET[facing]
                            if chest_type == "right":
                                dx, dz = -dx, -dz
                            bx, by, bz = block["pos"][0].value, block["pos"][1].value, block["pos"][2].value
                            px, pz = bx + dx, bz + dz
                            if 0 <= px < oldsize[0].value and 0 <= pz < oldsize[2].value:
                                partner_idx = getStructureBlockIndex(oldsize[1].value, oldsize[2].value, px, by, pz)
                                partner_entry = newBlocks[partner_idx]
                                partner_block = original_blocks_by_index.get(partner_idx)
                                if partner_entry != -1 and partner_block is not None and newPalette[partner_entry]["name"].value == block_name:
                                    partner_props = _java_palette_props(palette[partner_block["state"].value])
                                    expected_partner_type = "right" if chest_type == "left" else "left"
                                    if partner_props.get("facing") == facing and partner_props.get("type") == expected_partner_type:
                                        paired = True
                                        pairlead = 1 if chest_type == "right" else 0
                                        partner_nbt = partner_block.get("nbt") or {}
                                        be_data.update({
                                            "pairlead": TAG_Byte(pairlead),
                                            "pairx": TAG_Int(px),
                                            "pairz": TAG_Int(pz),
                                        })
                    if not paired:
                        be_data["forceunpair"] = TAG_Byte(1)

                    if paired and pairlead == 1:
                        custom_name_tag = block_nbt.get("CustomName") or (partner_nbt.get("CustomName") if partner_nbt else None)
                        if custom_name_tag is not None:
                            be_data["CustomName"] = TAG_String(getCustomName(custom_name_tag))
                    elif not paired and "CustomName" in block_nbt:
                        be_data["CustomName"] = TAG_String(getCustomName(block_nbt["CustomName"]))

                    if "LootTable" in block_nbt:
                        lt = block_nbt["LootTable"].value
                        if lt.startswith("minecraft:"):
                            lt = lt[10:]
                        if not lt.startswith("loot_tables/"):
                            lt = f"loot_tables/{lt}"
                        if not lt.endswith(".json"):
                            lt = f"{lt}.json"
                        be_data["LootTable"] = TAG_String(lt)
                        if "LootTableSeed" in block_nbt:
                            seed = block_nbt["LootTableSeed"].value
                            be_data["LootTableSeed"] = TAG_Int(((seed + 0x80000000) & 0xFFFFFFFF) - 0x80000000)
                    else:
                        be_data["Items"] = TAG_List(
                            TAG_Compound, getItems(block_nbt.get("Items", []), structure_version, unmapped_items)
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
                                TAG_Compound, getItems(block["nbt"]["Items"], structure_version, unmapped_items)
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
    if unmapped_items:
        warnings.warn(f"Structure '{structure_id}' has {len(unmapped_items)} unmapped item(s) kept as-is: {', '.join(unmapped_items)}")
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