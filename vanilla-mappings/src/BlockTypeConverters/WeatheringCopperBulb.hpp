#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringCopperBulbProperties {
    std::string lit;
    std::string powered;

    static JavaWeatheringCopperBulbProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .lit = getProp(props, "lit"),
            .powered = getProp(props, "powered"),
        };
    }
};

using BedrockWeatheringCopperBulbProperties = CopperBulbStates;

class WeatheringCopperBulbTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperBulbProperties& /*properties*/) const {
        BedrockWeatheringCopperBulbProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperBulbProperties::fromMap(properties));
    }
};
