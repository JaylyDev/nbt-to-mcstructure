#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaKelpProperties {
    std::string age;

    static JavaKelpProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
        };
    }
};

using BedrockKelpProperties = KelpStates;

class KelpTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaKelpProperties& properties) const {
        if (id == "minecraft:kelp_plant") {
            BedrockKelpProperties plantStates{};
            plantStates.kelp_age = 0;
            return toBedrockBlock("minecraft:kelp", plantStates);
        }

        BedrockKelpProperties states{};
        states.kelp_age = parseIntRange<0, 25>(properties.age);
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaKelpProperties::fromMap(properties));
    }
};
