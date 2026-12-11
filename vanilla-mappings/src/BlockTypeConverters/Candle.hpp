#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaCandleProperties {
    std::string candles;
    std::string lit;
    std::string waterlogged;

    static JavaCandleProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "candles", "1"),
            getProp(props, "lit", "false"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockCandleProperties = BlackCandleStates;

class CandleTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCandleProperties& properties) const {
        BedrockCandleProperties state;
        state.candles = IntRange<0, 3>::fromRuntime(std::stoi(properties.candles) - 1);
        state.lit = (properties.lit == "true");
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCandleProperties::fromMap(properties));
    }
};
