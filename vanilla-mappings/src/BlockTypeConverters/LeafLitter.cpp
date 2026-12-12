#include "BlockTypeConverters/LeafLitter.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockLeafLitterProperties = LeafLitterStates;

JavaLeafLitterProperties JavaLeafLitterProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "segment_amount", "1"),
    };
}

BedrockBlock LeafLitterTypeConverter::convertTyped(const std::string& id, const JavaLeafLitterProperties& properties) const {
    BedrockLeafLitterProperties state{};
    const int amount = properties.segment_amount.empty() ? 1 : std::stoi(properties.segment_amount);
    state.growth = IntRange<0, 7>::fromRuntime(amount - 1);
    if (!properties.facing.empty()) {
        state.minecraft_cardinal_direction = properties.facing;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock LeafLitterTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLeafLitterProperties::fromMap(properties));
}
