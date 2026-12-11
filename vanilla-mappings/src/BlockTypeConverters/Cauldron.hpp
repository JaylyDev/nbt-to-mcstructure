#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCauldronProperties {
    std::string level;

    static JavaCauldronProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "level", ""),
        };
    }
};

using BedrockCauldronProperties = CauldronStates;

class CauldronTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCauldronProperties& properties) const {
        BedrockCauldronProperties states;
        states.cauldron_liquid = "water";
        states.fill_level = 0;

        if (id == "minecraft:lava_cauldron") {
            states.cauldron_liquid = "lava";
            states.fill_level = 6;
            return toBedrockBlock("minecraft:cauldron", states);
        } else if (id == "minecraft:powder_snow_cauldron") {
            states.cauldron_liquid = "powder_snow";
        }

        if (properties.level == "1") {
            states.fill_level = 3;
        } else if (properties.level == "2") {
            states.fill_level = 4;
        }
        if (properties.level == "3") {
            states.fill_level = 6;
        }

        return toBedrockBlock("minecraft:cauldron", states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCauldronProperties::fromMap(properties));
    }
};
