#include "BlockTypeConverters/FrostedIce.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockFrostedIceProperties = FrostedIceStates;

JavaFrostedIceProperties JavaFrostedIceProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock FrostedIceTypeConverter::convertTyped(const std::string& id, const JavaFrostedIceProperties& properties) const {
    BedrockFrostedIceProperties state{};
    state.age = parseIntRange<0, 15>(properties.age);

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock FrostedIceTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFrostedIceProperties::fromMap(properties));
}
