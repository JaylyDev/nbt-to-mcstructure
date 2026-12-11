#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCandleCakeProperties {
    std::string lit;

    static JavaCandleCakeProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "lit", "false"),
        };
    }
};

using BedrockCandleCakeProperties = BlackCandleCakeStates;

class CandleCakeTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCandleCakeProperties& properties) const {
        BedrockCandleCakeProperties state;
        state.lit = (properties.lit == "true");
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCandleCakeProperties::fromMap(properties));
    }
};
