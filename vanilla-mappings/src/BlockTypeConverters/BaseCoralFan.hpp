#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBaseCoralFanProperties {
    std::string waterlogged;

    static JavaBaseCoralFanProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockBaseCoralFanProperties = FireCoralFanStates;

class BaseCoralFanTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBaseCoralFanProperties& /*properties*/) const {
        BedrockBaseCoralFanProperties states;
        states.coral_fan_direction = 0;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBaseCoralFanProperties::fromMap(properties));
    }
};
