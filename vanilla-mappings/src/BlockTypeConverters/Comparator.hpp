#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaComparatorProperties {
    std::string facing;
    std::string mode;
    std::string powered;

    static JavaComparatorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "mode", "compare"),
            getProp(props, "powered", "false"),
        };
    }
};

using BedrockComparatorProperties = PoweredComparatorStates;

class ComparatorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaComparatorProperties& properties) const {
        BedrockComparatorProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        state.output_lit_bit = (properties.powered == "true");
        state.output_subtract_bit = (properties.mode == "subtract");
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaComparatorProperties::fromMap(properties));
    }
};
