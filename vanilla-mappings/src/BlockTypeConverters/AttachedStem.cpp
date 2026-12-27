#include "BlockTypeConverters/AttachedStem.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

namespace {
using BedrockAttachedStemProperties = PumpkinStemStates;
}

JavaAttachedStemProperties JavaAttachedStemProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", ""),
    };
}

BedrockBlock AttachedStemTypeConverter::convertTyped(const std::string& id, const JavaAttachedStemProperties& properties) const {
    BedrockAttachedStemProperties states;
    states.growth = 7;
    states.facing_direction = FacingDirectionStateConverter::fromHorizontalFacing(properties.facing);

    if (id == "minecraft:attached_melon_stem") {
        return toBedrockBlock("minecraft:melon_stem", states);
    }
    if (id == "minecraft:attached_pumpkin_stem") {
        return toBedrockBlock("minecraft:pumpkin_stem", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock AttachedStemTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaAttachedStemProperties::fromMap(properties));
}
