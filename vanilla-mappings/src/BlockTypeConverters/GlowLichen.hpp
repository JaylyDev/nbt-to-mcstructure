#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaGlowLichenProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaGlowLichenProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "down"),
            getProp(props, "east"),
            getProp(props, "north"),
            getProp(props, "south"),
            getProp(props, "up"),
            getProp(props, "waterlogged"),
            getProp(props, "west"),
        };
    }
};

using BedrockGlowLichenProperties = GlowLichenStates;

class GlowLichenTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaGlowLichenProperties& properties) const {
        BedrockGlowLichenProperties state{};
        int bits = 0;
        if (properties.east == "true") bits += 32;
        if (properties.north == "true") bits += 16;
        if (properties.west == "true") bits += 8;
        if (properties.south == "true") bits += 4;
        if (properties.up == "true") bits += 2;
        if (properties.down == "true") bits += 1;
        state.multi_face_direction_bits = IntRange<0, 63>::fromRuntime(bits);
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaGlowLichenProperties::fromMap(properties));
    }
};
