#include "BlockTypeConverters/BubbleColumn.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBubbleColumnProperties = BubbleColumnStates;
}

JavaBubbleColumnProperties JavaBubbleColumnProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "drag", "false"),
    };
}

BedrockBlock BubbleColumnTypeConverter::convertTyped(const std::string& id, const JavaBubbleColumnProperties& properties) const {
    BedrockBubbleColumnProperties state;
    state.drag_down = false;
    // implement
    if (properties.drag == "true") {
        state.drag_down = true;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock BubbleColumnTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBubbleColumnProperties::fromMap(properties));
}
