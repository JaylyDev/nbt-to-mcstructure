#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCoralFanProperties {
    std::string waterlogged;

    static JavaCoralFanProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockCoralFanProperties = BrainCoralFanStates;

class CoralFanTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCoralFanProperties& /*properties*/) const {
        BedrockCoralFanProperties state;
        state.coral_fan_direction = 0;
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCoralFanProperties::fromMap(properties));
    }
};
