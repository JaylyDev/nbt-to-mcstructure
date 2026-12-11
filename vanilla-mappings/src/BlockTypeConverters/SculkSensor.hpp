#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSculkSensorProperties {
    std::string power;
    std::string sculk_sensor_phase;
    std::string waterlogged;

    static JavaSculkSensorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "power"),
            getProp(props, "sculk_sensor_phase"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockSculkSensorProperties = SculkSensorStates;

class SculkSensorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkSensorProperties& /*properties*/) const {
        BedrockSculkSensorProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSculkSensorProperties::fromMap(properties));
    }
};
