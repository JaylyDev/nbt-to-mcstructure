#include "BlockTypeConverters/ShelfMushroom.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockShelfMushroomProperties = ShelfMushroomStates;

JavaShelfMushroomProperties JavaShelfMushroomProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
        getProp(props, "facing", "south"),
    };
}

BedrockBlock ShelfMushroomTypeConverter::convertTyped(const std::string& id, const JavaShelfMushroomProperties& properties) const {
    BedrockShelfMushroomProperties states{};
    states.growth = parseIntRange<0, 7>(properties.age);
    states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock(id, states);
}

BedrockBlock ShelfMushroomTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaShelfMushroomProperties::fromMap(properties));
}
