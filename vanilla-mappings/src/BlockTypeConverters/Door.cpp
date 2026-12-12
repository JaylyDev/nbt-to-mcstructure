#include "BlockTypeConverters/Door.h"

#include "Data/VanillaData.h"

using BedrockDoorProperties = AcaciaDoorStates;

JavaDoorProperties JavaDoorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "half"),
        getProp(props, "hinge"),
        getProp(props, "open"),
        getProp(props, "powered"),
    };
}

BedrockBlock DoorTypeConverter::convertTyped(const std::string& id, const JavaDoorProperties& properties) const {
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

BedrockBlock DoorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDoorProperties::fromMap(properties));
}
