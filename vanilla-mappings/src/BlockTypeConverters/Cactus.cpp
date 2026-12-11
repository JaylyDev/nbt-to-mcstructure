#include "BlockTypeConverters/Cactus.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockCactusProperties = CactusStates;
}

JavaCactusProperties JavaCactusProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock CactusTypeConverter::convertTyped(const std::string& id, const JavaCactusProperties& properties) const {
    BedrockCactusProperties state;
    state.age = parseIntRange<0, 15>(properties.age);
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CactusTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCactusProperties::fromMap(properties));
}
