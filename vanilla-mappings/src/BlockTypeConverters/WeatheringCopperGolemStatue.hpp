#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringCopperGolemStatueProperties {
    std::string copper_golem_pose;
    std::string facing;
    std::string waterlogged;

    static JavaWeatheringCopperGolemStatueProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .copper_golem_pose = getProp(props, "copper_golem_pose"),
            .facing = getProp(props, "facing"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockWeatheringCopperGolemStatueProperties = CopperGolemStatueStates;

class WeatheringCopperGolemStatueTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperGolemStatueProperties& properties) const {
        BedrockWeatheringCopperGolemStatueProperties states{};
        states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperGolemStatueProperties::fromMap(properties));
    }
};
