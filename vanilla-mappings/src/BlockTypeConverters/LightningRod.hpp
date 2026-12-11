#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLightningRodProperties {
    std::string facing;
    std::string powered;
    std::string waterlogged;

    static JavaLightningRodProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "powered"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockLightningRodProperties = LightningRodStates;

class LightningRodTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLightningRodProperties& /*properties*/) const {
        BedrockLightningRodProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLightningRodProperties::fromMap(properties));
    }
};
