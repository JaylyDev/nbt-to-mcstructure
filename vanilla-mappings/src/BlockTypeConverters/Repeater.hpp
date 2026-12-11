#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaRepeaterProperties {
    std::string delay;
    std::string facing;
    std::string locked;
    std::string powered;

    static JavaRepeaterProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "delay"),
            getProp(props, "facing"),
            getProp(props, "locked"),
            getProp(props, "powered"),
        };
    }
};

using BedrockRepeaterProperties = PoweredRepeaterStates;

class RepeaterTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRepeaterProperties& /*properties*/) const {
        BedrockRepeaterProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaRepeaterProperties::fromMap(properties));
    }
};
