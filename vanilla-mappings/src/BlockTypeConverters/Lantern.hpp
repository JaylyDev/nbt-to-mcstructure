#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLanternProperties {
    std::string hanging;
    std::string waterlogged;

    static JavaLanternProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "hanging"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockLanternProperties = LanternStates;

class LanternTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLanternProperties& /*properties*/) const {
        BedrockLanternProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLanternProperties::fromMap(properties));
    }
};
