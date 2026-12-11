#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCocoaProperties {
    std::string age;
    std::string facing;

    static JavaCocoaProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
            getProp(props, "facing", "south"),
        };
    }
};

using BedrockCocoaProperties = CocoaStates;

class CocoaTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCocoaProperties& properties) const {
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

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCocoaProperties::fromMap(properties));
    }
};
