#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSmokerProperties {
    std::string facing;
    std::string lit;

    static JavaSmokerProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "lit"),
        };
    }
};

using BedrockSmokerProperties = SmokerStates;

class SmokerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSmokerProperties& /*properties*/) const {
        BedrockSmokerProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSmokerProperties::fromMap(properties));
    }
};
