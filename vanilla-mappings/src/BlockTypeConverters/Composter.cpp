#include "BlockTypeConverters/Composter.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockComposterProperties = ComposterStates;
}

JavaComposterProperties JavaComposterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "level", "0"),
    };
}

BedrockBlock ComposterTypeConverter::convertTyped(const std::string& id, const JavaComposterProperties& properties) const {
    BedrockComposterProperties state;
    state.composter_fill_level = parseIntRange<0, 8>(properties.level);
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock ComposterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaComposterProperties::fromMap(properties));
}
