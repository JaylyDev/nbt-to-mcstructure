#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeatheringCopperGolemStatueProperties {
    std::string copper_golem_pose;
    std::string facing;
    std::string waterlogged;

    static JavaWeatheringCopperGolemStatueProperties fromMap(const JavaPropertiesMap& props);
};

class WeatheringCopperGolemStatueTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperGolemStatueProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
