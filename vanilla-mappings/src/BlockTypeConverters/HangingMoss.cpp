#include "BlockTypeConverters/HangingMoss.h"

#include "Data/VanillaData.h"

using BedrockHangingMossProperties = PaleHangingMossStates;

JavaHangingMossProperties JavaHangingMossProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "tip"),
    };
}

BedrockBlock HangingMossTypeConverter::convertTyped(const std::string& id, const JavaHangingMossProperties& properties) const {
    BedrockHangingMossProperties state{};
    state.tip = (properties.tip == "true");

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock HangingMossTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaHangingMossProperties::fromMap(properties));
}
