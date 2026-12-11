#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaBubbleColumnProperties {
    std::string drag;

    static JavaBubbleColumnProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "drag", "false"),
        };
    }
};

using BedrockBubbleColumnProperties = BubbleColumnStates;

class BubbleColumnTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBubbleColumnProperties& properties) const {
        BedrockBubbleColumnProperties state;
        state.drag_down = false;
        // implement
        if (properties.drag == "true") {
            state.drag_down = true;
        }
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBubbleColumnProperties::fromMap(properties));
    }
};
