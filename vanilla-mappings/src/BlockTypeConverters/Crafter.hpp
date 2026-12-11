#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCrafterProperties {
    std::string crafting;
    std::string orientation;
    std::string triggered;

    static JavaCrafterProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "crafting", "false"),
            getProp(props, "orientation", "north_up"),
            getProp(props, "triggered", "false"),
        };
    }
};

using BedrockCrafterProperties = CrafterStates;

class CrafterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCrafterProperties& properties) const {
        BedrockCrafterProperties state;
        state.crafting = (properties.crafting == "true");
        state.orientation = properties.orientation.empty() ? "north_up" : properties.orientation;
        state.triggered_bit = (properties.triggered == "true");
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCrafterProperties::fromMap(properties));
    }
};
