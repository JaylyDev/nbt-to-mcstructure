"""Builds Bedrock format version 2 .mcstructure NBT documents."""
from pynbt import NBTFile, TAG_Compound, TAG_Int, TAG_Int_Array, TAG_List

FORMAT_VERSION = 2


def build_structure(
    size: list[TAG_Int],
    block_indices: list[int],
    extra_block_indices: list[int] | None,
    block_palette: list[dict],
    block_position_data: dict[str, TAG_Compound],
    entities: list[TAG_Compound],
) -> tuple[NBTFile, int]:
    """Assemble a format version 2 .mcstructure NBT document.
    @param size Structure dimensions [x, y, z] as TAG_Int entries.
    @param block_indices Primary block layer palette indices.
    @param extra_block_indices Secondary layer indices, or None when no extra blocks exist.
    @param block_palette Bedrock block palette compounds.
    @param block_position_data Map of linear block index strings to block entity compounds.
    @param entities Bedrock entity compounds.
    @returns Tuple of the NBTFile and estimated serialized byte size.
    """
    layers = [TAG_Int_Array(block_indices)]
    if extra_block_indices is not None:
        layers.append(TAG_Int_Array(extra_block_indices))

    structure = {
        "format_version": TAG_Int(FORMAT_VERSION),
        "size": TAG_List(TAG_Int, size),
        "structure_world_origin": TAG_List(TAG_Int, [0, 0, 0]),
        "structure": TAG_Compound(
            {
                "block_indices": TAG_List(TAG_Int_Array, layers),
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
    return NBTFile(value=structure), len(block_indices) * 4 * len(layers)
