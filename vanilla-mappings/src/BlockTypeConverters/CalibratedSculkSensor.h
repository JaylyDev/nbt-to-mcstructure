#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCalibratedSculkSensorProperties {
    std::string facing;
    std::string power;
    std::string sculk_sensor_phase;
    std::string waterlogged;

    static JavaCalibratedSculkSensorProperties fromMap(const JavaPropertiesMap& props);
};

class CalibratedSculkSensorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCalibratedSculkSensorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
