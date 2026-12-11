#include "BlockTypeConverters/Cocoa.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCocoaProperties = CocoaStates;
}

JavaCocoaProperties JavaCocoaProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
        getProp(props, "facing", "south"),
    };
}

BedrockBlock CocoaTypeConverter::convertTyped(const std::string& id, const JavaCocoaProperties& properties) const {
    BedrockCocoaProperties state;
    state.age = 0;
    state.direction = 0;

    if (properties.age == "0") {
        state.age = 0;
    } else if (properties.age == "1") {
        state.age = 1;
    } else if (properties.age == "2") {
        state.age = 2;
    }

    if (properties.facing == "north") {
        state.direction = 2;
    } else if (properties.facing == "south") {
        state.direction = 0;
    } else if (properties.facing == "west") {
        state.direction = 1;
    } else if (properties.facing == "east") {
        state.direction = 3;
    }

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CocoaTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCocoaProperties::fromMap(properties));
}
