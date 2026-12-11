"""Builds Bedrock format version 2 .mcstructure NBT documents."""
import io
import zlib
from pynbt import NBTFile, TAG_Byte_Array, TAG_Compound, TAG_Int, TAG_Int_Array, TAG_List

FORMAT_VERSION = 2


def build_structure(
    size: list[TAG_Int],
    block_indices: list[int],
    extra_block_indices: list[int] | None,
    block_palette: list[dict],
    block_position_data: dict[str, TAG_Compound],
    entities: list[TAG_Compound],
    compression: bool = True,
) -> tuple[NBTFile, int]:
    """Assemble a format version 2 .mcstructure NBT document.
    @param size Structure dimensions [x, y, z] as TAG_Int entries.
    @param block_indices Primary block layer palette indices.
    @param extra_block_indices Secondary layer indices, or None when no extra blocks exist.
    @param block_palette Bedrock block palette compounds.
    @param block_position_data Map of linear block index strings to block entity compounds.
    @param entities Bedrock entity compounds.
    @param compression Whether to store the structure compound zlib-compressed.
    @returns Tuple of the NBTFile and estimated serialized byte size.
    """
    layers = [TAG_Int_Array(block_indices)]
    if extra_block_indices is not None:
        layers.append(TAG_Int_Array(extra_block_indices))

    structure_data = {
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

    if compression:
        # Bedrock 26.60+ stores the serialized structure compound as a zlib byte array.
        buf = io.BytesIO()
        NBTFile(value=structure_data).save(buf.write, True)
        compressed = zlib.compress(buf.getvalue())
        structure_tag = TAG_Byte_Array(compressed)
        estimated_size = len(compressed)
    else:
        structure_tag = TAG_Compound(structure_data)
        estimated_size = len(block_indices) * 4 * len(layers)

    root = {
        "compression": TAG_Int(1 if compression else 0),
        "format_version": TAG_Int(FORMAT_VERSION),
        "size": TAG_List(TAG_Int, size),
        "structure_world_origin": TAG_List(TAG_Int, [0, 0, 0]),
        "structure": structure_tag,
    }
    return NBTFile(value=root), estimated_size


def decompress_structure(mcstruct: NBTFile) -> None:
    """Decompress the zlib "structure" tag of a v2 .mcstructure root in place.
    @param mcstruct Root NBTFile of a format version 2 .mcstructure document.
    """
    structure = mcstruct.get("structure")
    if isinstance(structure, TAG_Byte_Array):
        raw = zlib.decompress(bytes(structure.value))
        mcstruct["structure"] = TAG_Compound(NBTFile(io.BytesIO(raw), little_endian=True))