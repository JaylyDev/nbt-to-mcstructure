#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaCaveVinesProperties {
    std::string age;
    std::string berries;

    static JavaCaveVinesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
            getProp(props, "berries", "false"),
        };
    }
};

using BedrockCaveVinesProperties = CaveVinesStates;

class CaveVinesTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCaveVinesProperties& properties) const {
        BedrockCaveVinesProperties state;
        state.growing_plant_age = parseIntRange<0, 25>(properties.age);
        // implement
        if (properties.berries == "true") {
            return toBedrockBlock("minecraft:cave_vines_head_with_berries", state);
        }
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCaveVinesProperties::fromMap(properties));
    }
};
