#include "BlockTypeConverters/Cake.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockCakeProperties = CakeStates;
}

JavaCakeProperties JavaCakeProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "bites", "0"),
    };
}

BedrockBlock CakeTypeConverter::convertTyped(const std::string& id, const JavaCakeProperties& properties) const {
    BedrockCakeProperties state;
    state.bite_counter = parseIntRange<0, 6>(properties.bites);
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CakeTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCakeProperties::fromMap(properties));
}
