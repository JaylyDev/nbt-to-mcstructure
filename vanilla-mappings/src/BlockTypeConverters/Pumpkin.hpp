#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaPumpkinProperties {
    static JavaPumpkinProperties fromMap(const JavaPropertiesMap& /*props*/) {
        return {};
    }
};

struct JavaJackOLanternProperties {
    std::string facing;

    static JavaJackOLanternProperties fromMap(const JavaPropertiesMap& props) {
        return {getProp(props, "facing", "north")};
    }
};

using BedrockPumpkinProperties = PumpkinStates;
using BedrockJackOLanternProperties = PumpkinStates;

class PumpkinTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPumpkinProperties& /*properties*/) const {
        BedrockPumpkinProperties states{};
        states.minecraft_cardinal_direction = "north";
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPumpkinProperties::fromMap(properties));
    }
};

class JackOLanternTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaJackOLanternProperties& properties) const {
        BedrockJackOLanternProperties states{};
        states.minecraft_cardinal_direction = properties.facing;
        if (id == "minecraft:jack_o_lantern") {
            return toBedrockBlock("minecraft:lit_pumpkin", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaJackOLanternProperties::fromMap(properties));
    }
};
