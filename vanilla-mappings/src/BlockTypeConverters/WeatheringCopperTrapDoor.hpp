#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaWeatheringCopperTrapdoorProperties {
    std::string facing;
    std::string half;
    std::string open;
    std::string powered;
    std::string waterlogged;

    static JavaWeatheringCopperTrapdoorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
            .half = getProp(props, "half"),
            .open = getProp(props, "open"),
            .powered = getProp(props, "powered"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using JavaWeatheringCopperTrapDoorProperties = JavaWeatheringCopperTrapdoorProperties;
using BedrockWeatheringCopperTrapdoorProperties = CopperTrapdoorStates;
using BedrockWeatheringCopperTrapDoorProperties = BedrockWeatheringCopperTrapdoorProperties;

class WeatheringCopperTrapdoorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperTrapdoorProperties& properties) const {
        BedrockWeatheringCopperTrapdoorProperties states{};
        states.direction = 0;
        states.open_bit = properties.open == "true";
        states.upside_down_bit = properties.half == "top";

        if (properties.facing == "north") {
            states.direction = 2;
        } else if (properties.facing == "south") {
            states.direction = 0;
        } else if (properties.facing == "east") {
            states.direction = 3;
        } else if (properties.facing == "west") {
            states.direction = 1;
        }

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperTrapdoorProperties::fromMap(properties));
    }
};

using WeatheringCopperTrapDoorTypeConverter = WeatheringCopperTrapdoorTypeConverter;
