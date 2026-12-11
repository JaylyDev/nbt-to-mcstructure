#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTintedParticleLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaTintedParticleLeavesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .distance = getProp(props, "distance"),
            .persistent = getProp(props, "persistent"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockTintedParticleLeavesProperties = OakLeavesStates;

class TintedParticleLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTintedParticleLeavesProperties& properties) const {
        BedrockTintedParticleLeavesProperties states{};
        states.persistent_bit = properties.persistent == "true";
        states.update_bit = false;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTintedParticleLeavesProperties::fromMap(properties));
    }
};
