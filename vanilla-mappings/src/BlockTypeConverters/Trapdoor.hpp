#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaTrapdoorProperties {
    std::string facing;
    std::string half;
    std::string open;
    std::string powered;
    std::string waterlogged;

    static JavaTrapdoorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
            .half = getProp(props, "half"),
            .open = getProp(props, "open"),
            .powered = getProp(props, "powered"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockTrapdoorProperties = AcaciaTrapdoorStates;

class TrapdoorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTrapdoorProperties& properties) const {
        BedrockTrapdoorProperties states{};
        states.direction = 0;
        states.open_bit = properties.open == "true";
        states.upside_down_bit = properties.half == "top";

        if (properties.facing == "east") {
            states.direction = 0;
        } else if (properties.facing == "west") {
            states.direction = 1;
        } else if (properties.facing == "south") {
            states.direction = 2;
        } else if (properties.facing == "north") {
            states.direction = 3;
        }

        if (id == "minecraft:oak_trapdoor") {
            return toBedrockBlock("minecraft:trapdoor", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTrapdoorProperties::fromMap(properties));
    }
};
