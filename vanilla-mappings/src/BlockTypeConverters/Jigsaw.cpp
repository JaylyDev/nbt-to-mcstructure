#include "BlockTypeConverters/Jigsaw.h"

#include "Data/VanillaData.h"

using BedrockJigsawProperties = JigsawStates;

JavaJigsawProperties JavaJigsawProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "orientation"),
    };
}

BedrockBlock JigsawTypeConverter::convertTyped(const std::string& id, const JavaJigsawProperties& properties) const {
    BedrockJigsawProperties state{};
    state.facing_direction = 0;
    state.rotation = 0;

    if (properties.orientation == "down_east") {
        state.facing_direction = 0;
        state.rotation = 1;
    } else if (properties.orientation == "down_north") {
        state.facing_direction = 0;
        state.rotation = 0;
    } else if (properties.orientation == "down_south") {
        state.facing_direction = 0;
        state.rotation = 2;
    } else if (properties.orientation == "down_west") {
        state.facing_direction = 0;
        state.rotation = 3;
    } else if (properties.orientation == "up_east") {
        state.facing_direction = 1;
        state.rotation = 1;
    } else if (properties.orientation == "up_north") {
        state.facing_direction = 1;
        state.rotation = 0;
    } else if (properties.orientation == "up_south") {
        state.facing_direction = 1;
        state.rotation = 2;
    } else if (properties.orientation == "up_west") {
        state.facing_direction = 1;
        state.rotation = 3;
    } else if (properties.orientation == "west_up") {
        state.facing_direction = 4;
        state.rotation = 0;
    } else if (properties.orientation == "east_up") {
        state.facing_direction = 5;
        state.rotation = 0;
    } else if (properties.orientation == "north_up") {
        state.facing_direction = 2;
        state.rotation = 0;
    } else if (properties.orientation == "south_up") {
        state.facing_direction = 3;
        state.rotation = 0;
    }

    return toBedrockBlock(id, state);
}

BedrockBlock JigsawTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaJigsawProperties::fromMap(properties));
}
