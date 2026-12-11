#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaFlowerBedProperties {
    std::string facing;
    std::string flower_amount;

    static JavaFlowerBedProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "flower_amount", "1"),
        };
    }
};

using BedrockFlowerBedProperties = PinkPetalsStates;

class FlowerBedTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFlowerBedProperties& properties) const {
        BedrockFlowerBedProperties state{};
        const int amount = properties.flower_amount.empty() ? 1 : std::stoi(properties.flower_amount);
        state.growth = IntRange<0, 7>::fromRuntime(amount - 1);
        if (!properties.facing.empty()) {
            state.minecraft_cardinal_direction = properties.facing;
        }
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFlowerBedProperties::fromMap(properties));
    }
};
