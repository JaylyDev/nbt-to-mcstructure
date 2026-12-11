#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSulfurSpikeProperties {
    std::string thickness;
    std::string vertical_direction;
    std::string waterlogged;

    static JavaSulfurSpikeProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "thickness", "tip"),
            getProp(props, "vertical_direction", "up"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockSulfurSpikeProperties = SulfurSpikeStates;

class SulfurSpikeTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSulfurSpikeProperties& properties) const {
        BedrockSulfurSpikeProperties states{};
        if (properties.thickness == "tip_merge") {
            states.dripstone_thickness = "merge";
        } else if (!properties.thickness.empty()) {
            states.dripstone_thickness = properties.thickness;
        } else {
            states.dripstone_thickness = "tip";
        }
        states.hanging = (properties.vertical_direction == "down");
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSulfurSpikeProperties::fromMap(properties));
    }
};
