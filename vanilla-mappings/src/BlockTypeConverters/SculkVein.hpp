#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSculkVeinProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaSculkVeinProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "down"),
            getProp(props, "east"),
            getProp(props, "north"),
            getProp(props, "south"),
            getProp(props, "up"),
            getProp(props, "waterlogged"),
            getProp(props, "west"),
        };
    }
};

using BedrockSculkVeinProperties = SculkVeinStates;

class SculkVeinTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkVeinProperties& /*properties*/) const {
        BedrockSculkVeinProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSculkVeinProperties::fromMap(properties));
    }
};
