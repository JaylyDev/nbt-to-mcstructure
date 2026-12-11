#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaPressurePlateProperties {
    std::string powered;

    static JavaPressurePlateProperties fromMap(const JavaPropertiesMap& props) {
        return {getProp(props, "powered", "false")};
    }
};

struct JavaWeightedPressurePlateProperties {
    std::string power;

    static JavaWeightedPressurePlateProperties fromMap(const JavaPropertiesMap& props) {
        return {getProp(props, "power", "0")};
    }
};

using BedrockPressurePlateProperties = StonePressurePlateStates;
using BedrockWeightedPressurePlateProperties = HeavyWeightedPressurePlateStates;

class PressurePlateTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPressurePlateProperties& properties) const {
        BedrockPressurePlateProperties states{};
        states.redstone_signal = 0;

        if (properties.powered == "true") {
            states.redstone_signal = 15;
        } else if (properties.powered == "false") {
            states.redstone_signal = 0;
        }

        if (id == "minecraft:oak_pressure_plate") {
            return toBedrockBlock("minecraft:wooden_pressure_plate", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPressurePlateProperties::fromMap(properties));
    }
};

class WeightedPressurePlateTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeightedPressurePlateProperties& properties) const {
        BedrockWeightedPressurePlateProperties states{};
        states.redstone_signal = parseIntRange<0, 15>(properties.power);
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeightedPressurePlateProperties::fromMap(properties));
    }
};
