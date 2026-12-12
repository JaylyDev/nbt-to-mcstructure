#include "BlockTypeConverters/AttachedStem.h"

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
    states.facing_direction = 0;
    states.growth = 7;

    if (properties.facing == "north") {
        states.facing_direction = 2;
    } else if (properties.facing == "south") {
        states.facing_direction = 3;
    } else if (properties.facing == "west") {
        states.facing_direction = 4;
    } else if (properties.facing == "east") {
        states.facing_direction = 5;
    }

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
