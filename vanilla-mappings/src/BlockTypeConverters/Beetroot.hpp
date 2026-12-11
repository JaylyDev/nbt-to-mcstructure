#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBeetrootProperties {
    std::string age;

    static JavaBeetrootProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
        };
    }
};

using BedrockBeetrootProperties = BeetrootStates;

class BeetrootTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBeetrootProperties& properties) const {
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

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBeetrootProperties::fromMap(properties));
    }
};
