#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBigDripleafProperties {
    std::string facing;
    std::string tilt;
    std::string waterlogged;

    static JavaBigDripleafProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "tilt", "none"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockBigDripleafProperties = BigDripleafStates;

class BigDripleafTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBigDripleafProperties& properties) const {
        BedrockBigDripleafProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;

        if (properties.tilt == "full") {
            state.big_dripleaf_tilt = "full_tilt";
        } else if (properties.tilt == "partial") {
            state.big_dripleaf_tilt = "partial_tilt";
        } else if (properties.tilt == "unstable") {
            state.big_dripleaf_tilt = "unstable";
        } else {
            state.big_dripleaf_tilt = "none";
        }

        state.big_dripleaf_head = true;
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBigDripleafProperties::fromMap(properties));
    }
};
