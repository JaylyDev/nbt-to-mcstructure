#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaVineProperties {
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string west;

    static JavaVineProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .east = getProp(props, "east"),
            .north = getProp(props, "north"),
            .south = getProp(props, "south"),
            .up = getProp(props, "up"),
            .west = getProp(props, "west"),
        };
    }
};

using BedrockVineProperties = VineStates;

class VineTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaVineProperties& /*properties*/) const {
        BedrockVineProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaVineProperties::fromMap(properties));
    }
};
