#include "BlockTypeConverters/MangrovePropagule.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockMangrovePropaguleProperties = MangrovePropaguleStates;

JavaMangrovePropaguleProperties JavaMangrovePropaguleProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
        getProp(props, "hanging"),
        getProp(props, "stage"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock MangrovePropaguleTypeConverter::convertTyped(const std::string& id, const JavaMangrovePropaguleProperties& properties) const {
    BedrockMangrovePropaguleProperties state{};
    state.hanging = (properties.hanging == "true");
    state.propagule_stage = properties.age.empty() ? IntRange<0, 4>{0} : parseIntRange<0, 4>(properties.age);
    return toBedrockBlock(id, state);
}

BedrockBlock MangrovePropaguleTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaMangrovePropaguleProperties::fromMap(properties));
}
