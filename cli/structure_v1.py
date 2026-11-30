"""Builds Bedrock format version 1 .mcstructure NBT documents."""
from pynbt import NBTFile, TAG_Compound, TAG_Int, TAG_List

FORMAT_VERSION = 1


def build_structure(
    size: list[TAG_Int],
    block_indices: list[int],
    extra_block_indices: list[int],
    block_palette: list[dict],
    block_position_data: dict[str, TAG_Compound],
    entities: list[TAG_Compound],
) -> tuple[NBTFile, int]:
    """Assemble a format version 1 .mcstructure NBT document.
    @param size Structure dimensions [x, y, z] as TAG_Int entries.
    @param block_indices Primary block layer palette indices.
    @param extra_block_indices Secondary (waterlogged) block layer palette indices.
    @param block_palette Bedrock block palette compounds.
    @param block_position_data Map of linear block index strings to block entity compounds.
    @param entities Bedrock entity compounds.
    @returns Tuple of the NBTFile and estimated serialized byte size.
    """
    structure = {
        "format_version": TAG_Int(FORMAT_VERSION),
        "size": TAG_List(TAG_Int, size),
        "structure_world_origin": TAG_List(TAG_Int, [0, 0, 0]),
        "structure": TAG_Compound(
            {
                "block_indices": TAG_List(
                    TAG_List,
                    [
                        TAG_List(TAG_Int, block_indices),
                        TAG_List(TAG_Int, extra_block_indices),
                    ],
                ),
                "entities": TAG_List(TAG_Compound, entities),
                "palette": TAG_Compound(
                    {
                        "default": TAG_Compound(
                            {
                                "block_palette": TAG_List(TAG_Compound, block_palette),
                                "block_position_data": TAG_Compound(
                                    block_position_data
                                ),
                            }
                        )
                    }
                ),
            }
        ),
    }
    return NBTFile(value=structure), len(block_indices) * 8
