#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCalibratedSculkSensorProperties {
    std::string facing;
    std::string power;
    std::string sculk_sensor_phase;
    std::string waterlogged;

    static JavaCalibratedSculkSensorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "power", "0"),
            getProp(props, "sculk_sensor_phase", "inactive"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockCalibratedSculkSensorProperties = CalibratedSculkSensorStates;

class CalibratedSculkSensorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCalibratedSculkSensorProperties& properties) const {
        BedrockCalibratedSculkSensorProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        state.sculk_sensor_phase = 0;

        // sculk_sensor_phase: 0 = inactive, 1 = active, 2 = cooldown
        if (properties.sculk_sensor_phase == "active") {
            state.sculk_sensor_phase = 1;
        } else if (properties.sculk_sensor_phase == "cooldown") {
            state.sculk_sensor_phase = 2;
        }

        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCalibratedSculkSensorProperties::fromMap(properties));
    }
};
