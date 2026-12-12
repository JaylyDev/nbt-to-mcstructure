#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaWeatheringCopperChestProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringCopperChestTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperChestProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
