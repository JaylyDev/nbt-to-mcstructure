#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCampfireProperties {
    std::string facing;
    std::string lit;
    std::string signal_fire;
    std::string waterlogged;

    static JavaCampfireProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "lit", "true"),
            getProp(props, "signal_fire", "false"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockCampfireProperties = CampfireStates;

class CampfireTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCampfireProperties& properties) const {
        BedrockCampfireProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        state.extinguished = false;

        // lit is false if extinguished is true
        if (properties.lit == "false") {
            state.extinguished = true;
        }

        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCampfireProperties::fromMap(properties));
    }
};
