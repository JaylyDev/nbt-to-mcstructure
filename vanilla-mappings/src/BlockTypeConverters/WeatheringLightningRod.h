#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringLightningRodProperties {
    std::string facing;
    std::string powered;
    std::string waterlogged;

    static JavaWeatheringLightningRodProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringLightningRodTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringLightningRodProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
