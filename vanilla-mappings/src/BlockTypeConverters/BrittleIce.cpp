#include "BlockTypeConverters/BrittleIce.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockBrittleIceProperties = BrittleIceStates;
}

JavaBrittleIceProperties JavaBrittleIceProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock BrittleIceTypeConverter::convertTyped(const std::string& id, const JavaBrittleIceProperties& properties) const {
    BedrockBrittleIceProperties state;
    state.age = parseIntRange<0, 15>(properties.age);
    return toBedrockBlock(id, state);
}

BedrockBlock BrittleIceTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBrittleIceProperties::fromMap(properties));
}
