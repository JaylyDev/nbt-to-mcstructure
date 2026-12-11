#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaScaffoldingProperties {
    std::string bottom;
    std::string distance;
    std::string waterlogged;

    static JavaScaffoldingProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "bottom"),
            getProp(props, "distance"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockScaffoldingProperties = ScaffoldingStates;

class ScaffoldingTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaScaffoldingProperties& /*properties*/) const {
        BedrockScaffoldingProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaScaffoldingProperties::fromMap(properties));
    }
};
