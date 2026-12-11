#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLiquidProperties {
    std::string level;

    static JavaLiquidProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "level", "0"),
        };
    }
};

using BedrockLiquidProperties = LavaStates;

class LiquidTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLiquidProperties& /*properties*/) const {
        BedrockLiquidProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLiquidProperties::fromMap(properties));
    }
};
