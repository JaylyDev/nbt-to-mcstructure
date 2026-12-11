#include "BlockTypeConverters/Carrot.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockCarrotProperties = CarrotsStates;
}

JavaCarrotProperties JavaCarrotProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock CarrotTypeConverter::convertTyped(const std::string& id, const JavaCarrotProperties& properties) const {
    BedrockCarrotProperties state;
    state.growth = parseIntRange<0, 7>(properties.age);
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CarrotTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCarrotProperties::fromMap(properties));
}
