#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaPistonProperties {
    std::string facing;
    std::string type;
    std::string short_;
    std::string extended;

    static JavaPistonProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "type"),
            getProp(props, "short"),
            getProp(props, "extended"),
        };
    }
};

using BedrockPistonHeadProperties = PistonArmCollisionStates;

class PistonTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPistonProperties& properties) const {
        BedrockPistonHeadProperties states{};
        states.facing_direction = 0;

        if (properties.facing == "north") {
            states.facing_direction = 3;
        } else if (properties.facing == "south") {
            states.facing_direction = 2;
        } else if (properties.facing == "west") {
            states.facing_direction = 5;
        } else if (properties.facing == "east") {
            states.facing_direction = 4;
        }

        if (properties.type == "sticky") {
            return toBedrockBlock("minecraft:sticky_piston_arm_collision", states);
        }
        if (properties.type == "normal") {
            return toBedrockBlock("minecraft:piston_arm_collision", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPistonProperties::fromMap(properties));
    }
};
