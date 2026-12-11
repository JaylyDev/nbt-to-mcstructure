#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaIcicleProperties {
    std::string attached;
    std::string thickness;
    std::string vertical_direction;
    std::string waterlogged;

    static JavaIcicleProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "attached"),
            getProp(props, "thickness"),
            getProp(props, "vertical_direction"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockIcicleProperties = IcicleStates;

class IcicleTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaIcicleProperties& properties) const {
        BedrockIcicleProperties state{};
        state.attached_bit = (properties.attached == "true");
        state.hanging = (properties.vertical_direction == "down");

        if (properties.thickness == "tip_merge") {
            state.dripstone_thickness = "merge";
        } else if (!properties.thickness.empty()) {
            state.dripstone_thickness = properties.thickness;
        }

        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaIcicleProperties::fromMap(properties));
    }
};
