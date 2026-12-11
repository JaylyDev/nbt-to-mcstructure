#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaDecoratedPotProperties {
    std::string cracked;
    std::string facing;
    std::string waterlogged;

    static JavaDecoratedPotProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "cracked"),
            getProp(props, "facing"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockDecoratedPotProperties = DecoratedPotStates;

class DecoratedPotTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDecoratedPotProperties& properties) const {
        BedrockDecoratedPotProperties state{};
        state.direction = 0;

        if (properties.facing == "north") {
            state.direction = 0;
        } else if (properties.facing == "south") {
            state.direction = 2;
        } else if (properties.facing == "east") {
            state.direction = 3;
        } else if (properties.facing == "west") {
            state.direction = 1;
        }

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaDecoratedPotProperties::fromMap(properties));
    }
};
