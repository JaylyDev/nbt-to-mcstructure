#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaPotentSulfurProperties {
    std::string potent_sulfur_state;

    static JavaPotentSulfurProperties fromMap(const JavaPropertiesMap& props) {
        return {getProp(props, "potent_sulfur_state", "dry")};
    }
};

using BedrockPotentSulfurProperties = PotentSulfurStates;

class PotentSulfurTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPotentSulfurProperties& properties) const {
        BedrockPotentSulfurProperties states{};
        states.potent_sulfur_state = properties.potent_sulfur_state.empty() ? "dry" : properties.potent_sulfur_state;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPotentSulfurProperties::fromMap(properties));
    }
};
