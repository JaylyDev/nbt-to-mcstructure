#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLightProperties {
    std::string level;
    std::string waterlogged;

    static JavaLightProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "level", "0"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockLightProperties = EmptyStates;

class LightTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLightProperties& /*properties*/) const {
        BedrockLightProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLightProperties::fromMap(properties));
    }
};
