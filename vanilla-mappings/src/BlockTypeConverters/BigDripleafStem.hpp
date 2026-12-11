#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBigDripleafStemProperties {
    std::string facing;
    std::string waterlogged;

    static JavaBigDripleafStemProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

using BedrockBigDripleafStemProperties = BigDripleafStates;

class BigDripleafStemTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& /*id*/, const JavaBigDripleafStemProperties& properties) const {
        BedrockBigDripleafStemProperties state;
        // implement
        state.big_dripleaf_tilt = "none";
        state.big_dripleaf_head = false;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        return toBedrockBlock("minecraft:big_dripleaf", state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBigDripleafStemProperties::fromMap(properties));
    }
};
