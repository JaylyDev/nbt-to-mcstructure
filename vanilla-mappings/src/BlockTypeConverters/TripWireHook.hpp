#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTripWireHookProperties {
    std::string attached;
    std::string facing;
    std::string powered;

    static JavaTripWireHookProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .attached = getProp(props, "attached"),
            .facing = getProp(props, "facing"),
            .powered = getProp(props, "powered"),
        };
    }
};

using BedrockTripWireHookProperties = TripwireHookStates;

class TripWireHookTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTripWireHookProperties& /*properties*/) const {
        BedrockTripWireHookProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTripWireHookProperties::fromMap(properties));
    }
};
