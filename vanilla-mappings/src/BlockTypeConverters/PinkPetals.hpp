#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaPinkPetalsProperties {
    std::string facing;
    std::string flower_amount;

    static JavaPinkPetalsProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "flower_amount"),
        };
    }
};

using BedrockPinkPetalsProperties = PinkPetalsStates;

class PinkPetalsTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPinkPetalsProperties& /*properties*/) const {
        BedrockPinkPetalsProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPinkPetalsProperties::fromMap(properties));
    }
};
