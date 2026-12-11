#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCreakingHeartProperties {
    std::string axis;
    std::string creaking_heart_state;
    std::string natural;

    static JavaCreakingHeartProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "axis", "y"),
            getProp(props, "creaking_heart_state", "uprooted"),
            getProp(props, "natural", "false"),
        };
    }
};

using BedrockCreakingHeartProperties = CreakingHeartStates;

class CreakingHeartTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCreakingHeartProperties& properties) const {
        BedrockCreakingHeartProperties state;
        state.creaking_heart_state = properties.creaking_heart_state.empty() ? "uprooted" : properties.creaking_heart_state;
        state.natural = (properties.natural == "true");
        state.pillar_axis = properties.axis.empty() ? "y" : properties.axis;
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCreakingHeartProperties::fromMap(properties));
    }
};
