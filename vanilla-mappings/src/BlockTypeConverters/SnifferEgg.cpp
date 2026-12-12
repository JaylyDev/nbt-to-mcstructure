#include "BlockTypeConverters/SnifferEgg.h"

#include "Data/VanillaData.h"

using BedrockSnifferEggProperties = SnifferEggStates;

JavaSnifferEggProperties JavaSnifferEggProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "hatch"),
    };
}

BedrockBlock SnifferEggTypeConverter::convertTyped(const std::string& id, const JavaSnifferEggProperties& properties) const {
    BedrockSnifferEggProperties state{};
    if (properties.hatch == "1") {
        state.cracked_state = "cracked";
    } else if (properties.hatch == "2") {
        state.cracked_state = "max_cracked";
    } else {
        state.cracked_state = "no_cracks";
    }
    return toBedrockBlock(id, state);
}

BedrockBlock SnifferEggTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSnifferEggProperties::fromMap(properties));
}
