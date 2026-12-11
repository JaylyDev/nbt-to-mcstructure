#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaEnderChestProperties {
    std::string facing;
    std::string waterlogged;

    static JavaEnderChestProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockEnderChestProperties = EnderChestStates;

class EnderChestTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaEnderChestProperties& properties) const {
        BedrockEnderChestProperties state{};
        if (!properties.facing.empty()) {
            state.minecraft_cardinal_direction = properties.facing;
        }

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaEnderChestProperties::fromMap(properties));
    }
};
