#include "BlockTypeConverters/Multiface.h"

#include "BlockStateConverters/MultiFaceDirectionBits.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockMultifaceProperties = ResinClumpStates;

JavaMultifaceProperties JavaMultifaceProperties::fromMap(const JavaPropertiesMap& props) {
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

BedrockBlock MultifaceTypeConverter::convertTyped(const std::string& id, const JavaMultifaceProperties& properties) const {
    BedrockMultifaceProperties state{};
    state.multi_face_direction_bits = MultiFaceDirectionBitsStateConverter::fromFaces(
        properties.east, properties.north, properties.west, properties.south, properties.up, properties.down
    );
    return toBedrockBlock(id, state);
}

BedrockBlock MultifaceTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaMultifaceProperties::fromMap(properties));
}
