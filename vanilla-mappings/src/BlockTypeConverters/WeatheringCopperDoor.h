#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperDoorProperties {
    std::string facing;
    std::string half;
    std::string hinge;
    std::string open;
    std::string powered;

    static JavaWeatheringCopperDoorProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringCopperDoorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperDoorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
