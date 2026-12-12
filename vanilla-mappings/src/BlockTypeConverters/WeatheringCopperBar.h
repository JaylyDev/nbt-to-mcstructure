#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperBarProperties {
    std::string east;
    std::string north;
    std::string south;
    std::string waterlogged;
    std::string west;

    static JavaWeatheringCopperBarProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringCopperBarTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperBarProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
