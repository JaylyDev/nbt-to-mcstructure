#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaDriedGhastProperties {
    std::string facing;
    std::string hydration;
    std::string waterlogged;

    static JavaDriedGhastProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "hydration", "0"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockDriedGhastProperties = DriedGhastStates;

class DriedGhastTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDriedGhastProperties& properties) const {
        BedrockDriedGhastProperties state{};
        if (!properties.facing.empty()) {
            state.minecraft_cardinal_direction = properties.facing;
        }
        state.rehydration_level = parseIntRange<0, 3>(properties.hydration);
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaDriedGhastProperties::fromMap(properties));
    }
};
