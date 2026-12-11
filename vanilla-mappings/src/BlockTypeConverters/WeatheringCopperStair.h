#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperStairProperties {
    std::string facing;
    std::string half;
    std::string shape;
    std::string waterlogged;

    static JavaWeatheringCopperStairProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringCopperStairTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperStairProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
