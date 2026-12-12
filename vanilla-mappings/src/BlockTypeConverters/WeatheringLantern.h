#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringLanternProperties {
    std::string hanging;
    std::string waterlogged;

    static JavaWeatheringLanternProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringLanternTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringLanternProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
