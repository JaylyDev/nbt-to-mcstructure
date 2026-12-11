#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaHugeMushroomProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string west;

    static JavaHugeMushroomProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "down"),
            getProp(props, "east"),
            getProp(props, "north"),
            getProp(props, "south"),
            getProp(props, "up"),
            getProp(props, "west"),
        };
    }
};

using BedrockHugeMushroomProperties = BrownMushroomBlockStates;

class HugeMushroomTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHugeMushroomProperties& properties) const {
        BedrockHugeMushroomProperties state{};
        state.huge_mushroom_bits = 0;

        if (properties.down == "true" || (properties.east == "true" && properties.north == "true" && properties.south == "true")) {
            state.huge_mushroom_bits = 14;
        }

        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaHugeMushroomProperties::fromMap(properties));
    }
};
