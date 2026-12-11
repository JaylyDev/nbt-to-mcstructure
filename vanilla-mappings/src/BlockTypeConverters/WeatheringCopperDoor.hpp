#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWeatheringCopperDoorProperties {
    std::string facing;
    std::string half;
    std::string hinge;
    std::string open;
    std::string powered;

    static JavaWeatheringCopperDoorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
            .half = getProp(props, "half"),
            .hinge = getProp(props, "hinge"),
            .open = getProp(props, "open"),
            .powered = getProp(props, "powered"),
        };
    }
};

using BedrockWeatheringCopperDoorProperties = CopperDoorStates;

class WeatheringCopperDoorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeatheringCopperDoorProperties& /*properties*/) const {
        BedrockWeatheringCopperDoorProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeatheringCopperDoorProperties::fromMap(properties));
    }
};
