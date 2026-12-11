#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaMultifaceProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaMultifaceProperties fromMap(const JavaPropertiesMap& props) {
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

using BedrockMultifaceProperties = ResinClumpStates;

class MultifaceTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMultifaceProperties& /*properties*/) const {
        BedrockMultifaceProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaMultifaceProperties::fromMap(properties));
    }
};
