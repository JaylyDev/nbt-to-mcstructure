#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaLeavesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "distance"),
            getProp(props, "persistent"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockLeavesProperties = AcaciaLeavesStates;

class LeavesTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLeavesProperties& properties) const {
        BedrockLeavesProperties states{};
        states.persistent_bit = (properties.persistent == "true");
        states.update_bit = false;

        if (id == "minecraft:flowering_azalea_leaves") {
            return toBedrockBlock("minecraft:flowering_azalea", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLeavesProperties::fromMap(properties));
    }
};
