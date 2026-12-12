#include "BlockTypeConverters/Shelf.h"

#include "Data/VanillaData.h"

using BedrockShelfProperties = OakShelfStates;

JavaShelfProperties JavaShelfProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "powered", "false"),
        getProp(props, "side_chain", "unconnected"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock ShelfTypeConverter::convertTyped(const std::string& id, const JavaShelfProperties& properties) const {
    BedrockShelfProperties states{};
    states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    states.powered_bit = (properties.powered == "true");

    if (properties.side_chain == "right") {
        states.powered_shelf_type = 1;
    } else if (properties.side_chain == "center") {
        states.powered_shelf_type = 2;
    } else if (properties.side_chain == "left") {
        states.powered_shelf_type = 3;
    } else {
        states.powered_shelf_type = 0;
    }

    return toBedrockBlock(id, states);
}

BedrockBlock ShelfTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaShelfProperties::fromMap(properties));
}
