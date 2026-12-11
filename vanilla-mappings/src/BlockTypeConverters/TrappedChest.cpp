#include "BlockTypeConverters/TrappedChest.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTrappedChestProperties = TrappedChestStates;
}

JavaTrappedChestProperties JavaTrappedChestProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .type = getProp(props, "type"),
        .facing = getProp(props, "facing"),
        .waterlogged = getProp(props, "waterlogged"),
    };
}

BedrockBlock TrappedChestTypeConverter::convertTyped(const std::string& id, const JavaTrappedChestProperties& /*properties*/) const {
    BedrockTrappedChestProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TrappedChestTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTrappedChestProperties::fromMap(properties));
}
