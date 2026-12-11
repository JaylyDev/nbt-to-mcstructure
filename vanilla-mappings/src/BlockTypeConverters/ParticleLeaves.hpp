#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaParticleLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaParticleLeavesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "distance"),
            getProp(props, "persistent"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockParticleLeavesProperties = CherryLeavesStates;

class ParticleLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaParticleLeavesProperties& /*properties*/) const {
        BedrockParticleLeavesProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaParticleLeavesProperties::fromMap(properties));
    }
};
