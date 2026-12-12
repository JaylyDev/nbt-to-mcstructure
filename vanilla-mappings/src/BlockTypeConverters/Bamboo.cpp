#include "BlockTypeConverters/Bamboo.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBambooStalkProperties = BambooStates;
}

JavaBambooStalkProperties JavaBambooStalkProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
        getProp(props, "leaves", "none"),
        getProp(props, "stage", "0"),
    };
}

BedrockBlock BambooStalkTypeConverter::convertTyped(const std::string& id, const JavaBambooStalkProperties& properties) const {
    BedrockBambooStalkProperties states;
    states.age_bit = false;
    states.bamboo_leaf_size = "";
    states.bamboo_stalk_thickness = "";

    if (properties.leaves == "none") {
        states.bamboo_leaf_size = "no_leaves";
    } else if (properties.leaves == "small") {
        states.bamboo_leaf_size = "small_leaves";
    } else if (properties.leaves == "large") {
        states.bamboo_leaf_size = "large_leaves";
    }

    if (properties.stage == "0") {
        states.bamboo_stalk_thickness = "thin";
    } else if (properties.stage == "1") {
        states.bamboo_stalk_thickness = "thick";
    }

    return toBedrockBlock(id, states);
}

BedrockBlock BambooStalkTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBambooStalkProperties::fromMap(properties));
}
