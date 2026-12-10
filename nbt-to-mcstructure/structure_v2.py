"""Builds Bedrock format version 2 .mcstructure NBT documents."""
import io
import zlib
from pynbt import NBTFile, TAG_Byte_Array, TAG_Compound, TAG_Int, TAG_Int_Array, TAG_List

FORMAT_VERSION = 2
# Value of the root "compression" tag when the "structure" tag is zlib data.
ZLIB_COMPRESSION = 1


def _serialize_structure(structure: TAG_Compound) -> bytes:
    """Serializes a compound as a little-endian NBT document with an empty root name.
    @param structure The compound to serialize.
    @returns The serialized NBT bytes, starting with the TAG_Compound tag byte."""
    buf = io.BytesIO()
    NBTFile(value=structure.value, name="").save(buf.write, True)
    return buf.getvalue()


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

    structure = TAG_Compound(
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
    )

    if compression:
        # The whole structure compound is serialized as NBT and stored as a
        # zlib-compressed byte array (Minecraft Bedrock 26.60+).
        compressed = zlib.compress(_serialize_structure(structure))
        structure_tag = TAG_Byte_Array(bytearray(compressed))
        compression_tag = TAG_Int(ZLIB_COMPRESSION)
        estimated_size = len(compressed)
    else:
        structure_tag = structure
        compression_tag = TAG_Int(0)
        estimated_size = len(block_indices) * 4 * len(layers)

    root = {
        "compression": compression_tag,
        "format_version": TAG_Int(FORMAT_VERSION),
        "size": TAG_List(TAG_Int, size),
        "structure_world_origin": TAG_List(TAG_Int, [0, 0, 0]),
        "structure": structure_tag,
    }
    return NBTFile(value=root), estimated_size


def decompress_structure(mcstruct: NBTFile) -> None:
    """Parses the zlib-compressed "structure" tag of a .mcstructure root tag in place.
    Root tags whose "structure" tag is already a compound (uncompressed) are left unchanged.
    @param mcstruct Root NBTFile of a format version 2 .mcstructure document.
    """
    structure = mcstruct.get("structure")
    if isinstance(structure, TAG_Byte_Array):
        raw = zlib.decompress(bytes(structure.value))
        mcstruct["structure"] = NBTFile(io.BytesIO(raw), little_endian=True)