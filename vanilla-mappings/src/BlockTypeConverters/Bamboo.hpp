#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBambooStalkProperties {
    std::string age;
    std::string leaves;
    std::string stage;

    static JavaBambooStalkProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
            getProp(props, "leaves", "none"),
            getProp(props, "stage", "0"),
        };
    }
};

using BedrockBambooStalkProperties = BambooStates;

class BambooStalkTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBambooStalkProperties& properties) const {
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

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBambooStalkProperties::fromMap(properties));
    }
};
