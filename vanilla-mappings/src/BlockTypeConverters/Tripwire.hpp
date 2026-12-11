#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTripwireProperties {
    std::string attached;
    std::string disarmed;
    std::string east;
    std::string north;
    std::string powered;
    std::string south;
    std::string west;

    static JavaTripwireProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .attached = getProp(props, "attached"),
            .disarmed = getProp(props, "disarmed"),
            .east = getProp(props, "east"),
            .north = getProp(props, "north"),
            .powered = getProp(props, "powered"),
            .south = getProp(props, "south"),
            .west = getProp(props, "west"),
        };
    }
};

using BedrockTripwireProperties = TripWireStates;

class TripwireTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTripwireProperties& /*properties*/) const {
        BedrockTripwireProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTripwireProperties::fromMap(properties));
    }
};
