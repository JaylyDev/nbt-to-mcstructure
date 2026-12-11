#include "BlockTypeConverters/Brushable.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockBrushableProperties = SuspiciousGravelStates;
}

JavaBrushableProperties JavaBrushableProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "dusted", "0"),
    };
}

BedrockBlock BrushableTypeConverter::convertTyped(const std::string& id, const JavaBrushableProperties& properties) const {
    BedrockBrushableProperties state;
    state.brushed_progress = parseIntRange<0, 3>(properties.dusted);
    state.hanging = false;
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock BrushableTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBrushableProperties::fromMap(properties));
}
