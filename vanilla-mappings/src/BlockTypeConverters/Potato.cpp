#include "BlockTypeConverters/Potato.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockPotatoProperties = PotatoesStates;

JavaPotatoProperties JavaPotatoProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock PotatoTypeConverter::convertTyped(const std::string& id, const JavaPotatoProperties& properties) const {
    BedrockPotatoProperties state{};
    state.growth = properties.age.empty() ? IntRange<0, 7>{0} : parseIntRange<0, 7>(properties.age);
    return toBedrockBlock(id, state);
}

BedrockBlock PotatoTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPotatoProperties::fromMap(properties));
}
