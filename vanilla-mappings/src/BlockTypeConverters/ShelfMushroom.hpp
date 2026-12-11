#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaShelfMushroomProperties {
    std::string age;
    std::string facing;

    static JavaShelfMushroomProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
            getProp(props, "facing", "south"),
        };
    }
};

using BedrockShelfMushroomProperties = ShelfMushroomStates;

class ShelfMushroomTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaShelfMushroomProperties& properties) const {
        BedrockShelfMushroomProperties states{};
        states.growth = parseIntRange<0, 7>(properties.age);
        states.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaShelfMushroomProperties::fromMap(properties));
    }
};
