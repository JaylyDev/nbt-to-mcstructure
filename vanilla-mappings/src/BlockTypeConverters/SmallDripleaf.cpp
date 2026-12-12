#include "BlockTypeConverters/SmallDripleaf.h"

#include "Data/VanillaData.h"

using BedrockSmallDripleafProperties = SmallDripleafBlockStates;

JavaSmallDripleafProperties JavaSmallDripleafProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "half"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock SmallDripleafTypeConverter::convertTyped(const std::string& /*id*/, const JavaSmallDripleafProperties& properties) const {
    BedrockSmallDripleafProperties state{};
    state.upper_block_bit = (properties.half == "upper");
    if (properties.facing == "east") {
        state.minecraft_cardinal_direction = "north";
    } else if (properties.facing == "north") {
        state.minecraft_cardinal_direction = "west";
    } else if (properties.facing == "south") {
        state.minecraft_cardinal_direction = "east";
    } else if (properties.facing == "west") {
        state.minecraft_cardinal_direction = "south";
    }
    return toBedrockBlock("minecraft:small_dripleaf_block", state);
}

BedrockBlock SmallDripleafTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSmallDripleafProperties::fromMap(properties));
}
