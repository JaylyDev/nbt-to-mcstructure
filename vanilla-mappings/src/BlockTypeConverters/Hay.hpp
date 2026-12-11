#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaHayProperties {
    std::string axis;

    static JavaHayProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "axis"),
        };
    }
};

using BedrockHayProperties = HayBlockStates;

class HayTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHayProperties& properties) const {
        BedrockHayProperties state{};
        if (!properties.axis.empty()) {
            state.pillar_axis = properties.axis;
        }
        state.deprecated = 0;

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaHayProperties::fromMap(properties));
    }
};
