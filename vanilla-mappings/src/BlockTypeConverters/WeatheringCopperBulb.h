#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperBulbProperties {
    std::string lit;
    std::string powered;

    static JavaWeatheringCopperBulbProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringCopperBulbTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperBulbProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
