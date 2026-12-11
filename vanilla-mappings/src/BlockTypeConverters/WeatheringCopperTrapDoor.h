#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperTrapdoorProperties {
    std::string facing;
    std::string half;
    std::string open;
    std::string powered;
    std::string waterlogged;

    static JavaWeatheringCopperTrapdoorProperties fromMap(const JavaPropertiesMap& props);
};

using JavaWeatheringCopperTrapDoorProperties = JavaWeatheringCopperTrapdoorProperties;

class WeatheringCopperTrapdoorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperTrapdoorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

using WeatheringCopperTrapDoorTypeConverter = WeatheringCopperTrapdoorTypeConverter;
