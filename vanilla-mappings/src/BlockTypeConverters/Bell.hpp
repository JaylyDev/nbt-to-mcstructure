#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBellProperties {
    std::string attachment;
    std::string facing;
    std::string powered;

    static JavaBellProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "attachment", "floor"),
            getProp(props, "facing", "north"),
            getProp(props, "powered", "false"),
        };
    }
};

using BedrockBellProperties = BellStates;

class BellTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBellProperties& properties) const {
        BedrockBellProperties states;
        states.attachment = "";
        states.direction = 0;
        states.toggle_bit = false;

        if (properties.facing == "north") {
            states.direction = 0;
        } else if (properties.facing == "east") {
            states.direction = 1;
        } else if (properties.facing == "south") {
            states.direction = 2;
        } else if (properties.facing == "west") {
            states.direction = 3;
        }

        // floor = standing, ceiling = hanging, single_wall = side, double_wall = multiple
        if (properties.attachment == "floor") {
            states.attachment = "standing";
        } else if (properties.attachment == "ceiling") {
            states.attachment = "hanging";
        } else if (properties.attachment == "single_wall") {
            states.attachment = "side";
        } else if (properties.attachment == "double_wall") {
            states.attachment = "multiple";
        }

        if (properties.powered == "true") {
            states.toggle_bit = true;
        }

        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBellProperties::fromMap(properties));
    }
};
