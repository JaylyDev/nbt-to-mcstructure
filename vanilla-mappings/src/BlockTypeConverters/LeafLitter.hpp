#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaLeafLitterProperties {
    std::string facing;
    std::string segment_amount;

    static JavaLeafLitterProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "segment_amount", "1"),
        };
    }
};

using BedrockLeafLitterProperties = LeafLitterStates;

class LeafLitterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLeafLitterProperties& properties) const {
        BedrockLeafLitterProperties state{};
        const int amount = properties.segment_amount.empty() ? 1 : std::stoi(properties.segment_amount);
        state.growth = IntRange<0, 7>::fromRuntime(amount - 1);
        if (!properties.facing.empty()) {
            state.minecraft_cardinal_direction = properties.facing;
        }
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLeafLitterProperties::fromMap(properties));
    }
};
