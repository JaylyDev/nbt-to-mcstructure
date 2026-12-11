#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaFurnaceProperties {
    std::string facing;
    std::string lit;

    static JavaFurnaceProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "lit"),
        };
    }
};

using BedrockFurnaceProperties = FurnaceStates;

class FurnaceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFurnaceProperties& properties) const {
        BedrockFurnaceProperties state{};
        if (!properties.facing.empty()) {
            state.minecraft_cardinal_direction = properties.facing;
        }

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFurnaceProperties::fromMap(properties));
    }
};
