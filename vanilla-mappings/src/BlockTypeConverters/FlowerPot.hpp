#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaFlowerPotProperties {
    static JavaFlowerPotProperties fromMap(const JavaPropertiesMap& /*props*/) {
        return {};
    }
};

using BedrockFlowerPotProperties = FlowerPotStates;

class FlowerPotTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& /*id*/, const JavaFlowerPotProperties& /*properties*/) const {
        BedrockFlowerPotProperties states{};
        states.update_bit = false;
        return toBedrockBlock("minecraft:flower_pot", states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFlowerPotProperties::fromMap(properties));
    }
};
