#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaFireProperties {
    std::string age;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string west;

    static JavaFireProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
            getProp(props, "east"),
            getProp(props, "north"),
            getProp(props, "south"),
            getProp(props, "up"),
            getProp(props, "west"),
        };
    }
};

using BedrockFireProperties = FireStates;

class FireTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFireProperties& properties) const {
        BedrockFireProperties state{};
        state.age = parseIntRange<0, 15>(properties.age);
        state.minecraft_connection_east = (properties.east == "true");
        state.minecraft_connection_north = (properties.north == "true");
        state.minecraft_connection_south = (properties.south == "true");
        state.minecraft_connection_up = (properties.up == "true");
        state.minecraft_connection_west = (properties.west == "true");

        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFireProperties::fromMap(properties));
    }
};
