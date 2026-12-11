#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaWeatheringLightningRodProperties {
    std::string facing;
    std::string powered;
    std::string waterlogged;

    static JavaWeatheringLightningRodProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
            .powered = getProp(props, "powered"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockWeatheringLightningRodProperties = LightningRodStates;

class WeatheringLightningRodTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringLightningRodProperties& properties) const {
        BedrockWeatheringLightningRodProperties states{};
        states.facing_direction = 0;
        states.powered_bit = properties.powered == "true";

        if (properties.facing == "down") {
            states.facing_direction = 0;
        } else if (properties.facing == "up") {
            states.facing_direction = 1;
        } else if (properties.facing == "north") {
            states.facing_direction = 2;
        } else if (properties.facing == "south") {
            states.facing_direction = 3;
        } else if (properties.facing == "west") {
            states.facing_direction = 4;
        } else if (properties.facing == "east") {
            states.facing_direction = 5;
        }

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringLightningRodProperties::fromMap(properties));
    }
};
