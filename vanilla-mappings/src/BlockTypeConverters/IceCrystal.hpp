#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaIceCrystalProperties {
    std::string facing;
    std::string waterlogged;

    static JavaIceCrystalProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockIceCrystalProperties = IceCrystalStates;

class IceCrystalTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaIceCrystalProperties& properties) const {
        BedrockIceCrystalProperties state{};
        if (!properties.facing.empty()) {
            state.minecraft_block_face = properties.facing;
        }
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaIceCrystalProperties::fromMap(properties));
    }
};
