#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaRedstoneWireProperties {
    std::string east;
    std::string north;
    std::string power;
    std::string south;
    std::string west;

    static JavaRedstoneWireProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "east", "none"),
            getProp(props, "north", "none"),
            getProp(props, "power", "0"),
            getProp(props, "south", "none"),
            getProp(props, "west", "none"),
        };
    }
};

using BedrockRedstoneWireProperties = RedstoneWireStates;

class RedstoneWireTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRedstoneWireProperties& properties) const {
        BedrockRedstoneWireProperties states{};
        states.redstone_east = properties.east;
        states.redstone_north = properties.north;
        states.redstone_signal = parseIntRange<0, 15>(properties.power);
        states.redstone_south = properties.south;
        states.redstone_west = properties.west;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaRedstoneWireProperties::fromMap(properties));
    }
};
