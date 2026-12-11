#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSculkSensorProperties {
    std::string power;
    std::string sculk_sensor_phase;
    std::string waterlogged;

    static JavaSculkSensorProperties fromMap(const JavaPropertiesMap& props);
};

class SculkSensorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkSensorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
