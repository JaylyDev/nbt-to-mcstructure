#include "BlockTypeConverters/GlowLichen.h"

#include "BlockStateConverters/MultiFaceDirectionBits.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockGlowLichenProperties = GlowLichenStates;

JavaGlowLichenProperties JavaGlowLichenProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "down"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "up"),
        getProp(props, "waterlogged"),
        getProp(props, "west"),
    };
}

BedrockBlock GlowLichenTypeConverter::convertTyped(const std::string& id, const JavaGlowLichenProperties& properties) const {
    BedrockGlowLichenProperties state{};
    state.multi_face_direction_bits = MultiFaceDirectionBitsStateConverter::fromFaces(
        properties.east, properties.north, properties.west, properties.south, properties.up, properties.down
    );
    return toBedrockBlock(id, state);
}

BedrockBlock GlowLichenTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaGlowLichenProperties::fromMap(properties));
}
