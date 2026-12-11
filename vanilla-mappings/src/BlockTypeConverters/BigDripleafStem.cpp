#include "BlockTypeConverters/BigDripleafStem.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBigDripleafStemProperties = BigDripleafStates;
}

JavaBigDripleafStemProperties JavaBigDripleafStemProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock BigDripleafStemTypeConverter::convertTyped(const std::string& /*id*/, const JavaBigDripleafStemProperties& properties) const {
    BedrockBigDripleafStemProperties state;
    // implement
    state.big_dripleaf_tilt = "none";
    state.big_dripleaf_head = false;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock("minecraft:big_dripleaf", state);
}

BedrockBlock BigDripleafStemTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBigDripleafStemProperties::fromMap(properties));
}
