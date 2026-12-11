#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringCopperChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaWeatheringCopperChestProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .type = getProp(props, "type"),
            .facing = getProp(props, "facing"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockWeatheringCopperChestProperties = CopperChestStates;

class WeatheringCopperChestTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperChestProperties& properties) const {
        BedrockWeatheringCopperChestProperties states{};
        states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperChestProperties::fromMap(properties));
    }
};
