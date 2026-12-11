#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringLanternProperties {
    std::string hanging;
    std::string waterlogged;

    static JavaWeatheringLanternProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .hanging = getProp(props, "hanging"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockWeatheringLanternProperties = CopperLanternStates;

class WeatheringLanternTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringLanternProperties& properties) const {
        BedrockWeatheringLanternProperties states{};
        states.hanging = properties.hanging == "true";
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringLanternProperties::fromMap(properties));
    }
};
