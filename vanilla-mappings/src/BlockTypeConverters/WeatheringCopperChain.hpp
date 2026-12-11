#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringCopperChainProperties {
    std::string axis;
    std::string waterlogged;

    static JavaWeatheringCopperChainProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .axis = getProp(props, "axis"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockWeatheringCopperChainProperties = CopperChainStates;

class WeatheringCopperChainTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperChainProperties& properties) const {
        BedrockWeatheringCopperChainProperties states{};
        states.pillar_axis = properties.axis.empty() ? "y" : properties.axis;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperChainProperties::fromMap(properties));
    }
};
