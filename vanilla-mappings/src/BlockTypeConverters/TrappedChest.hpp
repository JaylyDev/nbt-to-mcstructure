#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTrappedChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaTrappedChestProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .type = getProp(props, "type"),
            .facing = getProp(props, "facing"),
            .waterlogged = getProp(props, "waterlogged"),
        };
    }
};

using BedrockTrappedChestProperties = TrappedChestStates;

class TrappedChestTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTrappedChestProperties& /*properties*/) const {
        BedrockTrappedChestProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTrappedChestProperties::fromMap(properties));
    }
};
