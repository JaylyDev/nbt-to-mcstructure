#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperChainProperties {
    std::string axis;
    std::string waterlogged;

    static JavaWeatheringCopperChainProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringCopperChainTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperChainProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
