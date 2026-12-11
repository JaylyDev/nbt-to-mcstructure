#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringCopperStairProperties {
    std::string facing;
    std::string half;
    std::string shape;
    std::string waterlogged;

    static JavaWeatheringCopperStairProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
            .half = getProp(props, "half"),
            .shape = getProp(props, "shape"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockWeatheringCopperStairProperties = CutCopperStairsStates;

class WeatheringCopperStairTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperStairProperties& /*properties*/) const {
        BedrockWeatheringCopperStairProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperStairProperties::fromMap(properties));
    }
};
