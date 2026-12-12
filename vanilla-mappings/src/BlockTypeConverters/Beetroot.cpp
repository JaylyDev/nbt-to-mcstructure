#include "BlockTypeConverters/Beetroot.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBeetrootProperties = BeetrootStates;
}

JavaBeetrootProperties JavaBeetrootProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock BeetrootTypeConverter::convertTyped(const std::string& id, const JavaBeetrootProperties& properties) const {
    BedrockBeetrootProperties states;
    states.growth = 0;

    if (properties.age == "0") {
        states.growth = 0;
    } else if (properties.age == "1") {
        states.growth = 3;
    } else if (properties.age == "2") {
        states.growth = 4;
    } else if (properties.age == "3") {
        states.growth = 7;
    }

    return toBedrockBlock("minecraft:beetroot", states);
}

BedrockBlock BeetrootTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBeetrootProperties::fromMap(properties));
}
