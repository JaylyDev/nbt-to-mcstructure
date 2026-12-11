#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaDoorProperties {
    std::string facing;
    std::string half;
    std::string hinge;
    std::string open;
    std::string powered;

    static JavaDoorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "half"),
            getProp(props, "hinge"),
            getProp(props, "open"),
            getProp(props, "powered"),
        };
    }
};

using BedrockDoorProperties = AcaciaDoorStates;

class DoorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDoorProperties& properties) const {
        BedrockDoorProperties states{};
        states.minecraft_cardinal_direction = "south";
        states.door_hinge_bit = false;
        states.open_bit = false;
        states.upper_block_bit = false;

        if (properties.facing == "north") {
            states.minecraft_cardinal_direction = "east";
        } else if (properties.facing == "south") {
            states.minecraft_cardinal_direction = "west";
        } else if (properties.facing == "west") {
            states.minecraft_cardinal_direction = "north";
        }

        if (properties.hinge == "right") {
            states.door_hinge_bit = true;
        }
        if (properties.open == "true") {
            states.open_bit = true;
        }
        if (properties.half == "upper") {
            states.upper_block_bit = true;
        }

        if (id == "minecraft:oak_door") {
            return toBedrockBlock("minecraft:wooden_door", states);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaDoorProperties::fromMap(properties));
    }
};
