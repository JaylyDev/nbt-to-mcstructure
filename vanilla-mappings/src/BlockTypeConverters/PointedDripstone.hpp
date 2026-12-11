#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaPointedDripstoneProperties {
    std::string thickness;
    std::string vertical_direction;
    std::string waterlogged;

    static JavaPointedDripstoneProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "thickness"),
            getProp(props, "vertical_direction"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockPointedDripstoneProperties = PointedDripstoneStates;

class PointedDripstoneTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPointedDripstoneProperties& /*properties*/) const {
        BedrockPointedDripstoneProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPointedDripstoneProperties::fromMap(properties));
    }
};
