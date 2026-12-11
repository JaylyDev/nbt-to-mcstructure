#include "BlockTypeConverters/SnifferEgg.h"

#include "Data/VanillaData.h"

using BedrockSnifferEggProperties = SnifferEggStates;

JavaSnifferEggProperties JavaSnifferEggProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "hatch"),
    };
}

BedrockBlock SnifferEggTypeConverter::convertTyped(const std::string& id, const JavaSnifferEggProperties& /*properties*/) const {
    BedrockSnifferEggProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock SnifferEggTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSnifferEggProperties::fromMap(properties));
}
