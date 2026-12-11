#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaUntintedParticleLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaUntintedParticleLeavesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .distance = getProp(props, "distance"),
            .persistent = getProp(props, "persistent"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockUntintedParticleLeavesProperties = CherryLeavesStates;

class UntintedParticleLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaUntintedParticleLeavesProperties& properties) const {
        BedrockUntintedParticleLeavesProperties states{};
        states.persistent_bit = properties.persistent == "true";
        states.update_bit = false;

        if (id == "minecraft:flowering_azalea_leaves") {
            return toBedrockBlock("minecraft:azalea_leaves_flowered", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaUntintedParticleLeavesProperties::fromMap(properties));
    }
};
