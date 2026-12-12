#include "BlockTypeConverters/HugeMushroom.h"

#include "Data/VanillaData.h"

using BedrockHugeMushroomProperties = BrownMushroomBlockStates;

JavaHugeMushroomProperties JavaHugeMushroomProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "down"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "up"),
        getProp(props, "west"),
    };
}

BedrockBlock HugeMushroomTypeConverter::convertTyped(const std::string& id, const JavaHugeMushroomProperties& properties) const {
    BedrockHugeMushroomProperties state{};
    state.huge_mushroom_bits = 0;

    const bool n = (properties.north == "true");
    const bool s = (properties.south == "true");
    const bool w = (properties.west == "true");
    const bool e = (properties.east == "true");
    const bool u = (properties.up == "true");
    const bool d = (properties.down == "true");

    if (id == "minecraft:mushroom_stem") {
        if (!n && !s && !w && !e && !u && !d) {
            state.huge_mushroom_bits = 0;
        } else if (!u && !d) {
            state.huge_mushroom_bits = 10;
        } else {
            state.huge_mushroom_bits = 15;
        }
    } else {
        if (!n && !s && !w && !e && !u && !d) {
            state.huge_mushroom_bits = 0;
        } else if ((n && s && w && e && u) || (!n && !s && !w && !e && !u && d)) {
            state.huge_mushroom_bits = 14;
        } else if (n) {
            if (w) {
                state.huge_mushroom_bits = 1;
            } else if (e) {
                state.huge_mushroom_bits = 3;
            } else {
                state.huge_mushroom_bits = 2;
            }
        } else if (s) {
            if (w) {
                state.huge_mushroom_bits = 7;
            } else if (e) {
                state.huge_mushroom_bits = 9;
            } else {
                state.huge_mushroom_bits = 8;
            }
        } else if (w) {
            state.huge_mushroom_bits = 4;
        } else if (e) {
            state.huge_mushroom_bits = 6;
        } else {
            state.huge_mushroom_bits = 5;
        }
    }

    return toBedrockBlock(id, state);
}

BedrockBlock HugeMushroomTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaHugeMushroomProperties::fromMap(properties));
}
