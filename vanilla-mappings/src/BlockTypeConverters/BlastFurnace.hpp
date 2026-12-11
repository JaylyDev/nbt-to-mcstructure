#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBlastFurnaceProperties {
    std::string facing;
    std::string lit;

    static JavaBlastFurnaceProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "lit", "false"),
        };
    }
};

using BedrockBlastFurnaceProperties = BlastFurnaceStates;

class BlastFurnaceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBlastFurnaceProperties& properties) const {
        BedrockBlastFurnaceProperties state;
        state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBlastFurnaceProperties::fromMap(properties));
    }
};
