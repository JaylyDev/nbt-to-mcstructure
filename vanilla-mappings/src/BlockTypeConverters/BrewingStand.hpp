#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBrewingStandProperties {
    std::string has_bottle_0;
    std::string has_bottle_1;
    std::string has_bottle_2;

    static JavaBrewingStandProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "has_bottle_0", "false"),
            getProp(props, "has_bottle_1", "false"),
            getProp(props, "has_bottle_2", "false"),
        };
    }
};

using BedrockBrewingStandProperties = BrewingStandStates;

class BrewingStandTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBrewingStandProperties& properties) const {
        BedrockBrewingStandProperties state;
        state.brewing_stand_slot_a_bit = (properties.has_bottle_0 == "true");
        state.brewing_stand_slot_b_bit = (properties.has_bottle_1 == "true");
        state.brewing_stand_slot_c_bit = (properties.has_bottle_2 == "true");
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBrewingStandProperties::fromMap(properties));
    }
};
