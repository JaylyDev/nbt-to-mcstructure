#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaAnvilProperties {
    std::string facing;

    static JavaAnvilProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
        };
    }
};

using BedrockAnvilProperties = AnvilStates;

class AnvilTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaAnvilProperties& properties) const {
        BedrockAnvilProperties states;
        states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaAnvilProperties::fromMap(properties));
    }
};
