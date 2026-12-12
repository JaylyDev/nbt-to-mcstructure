#include "BlockTypeConverters/TestBlock.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTestBlockProperties = EmptyStates;
}

JavaTestBlockProperties JavaTestBlockProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .mode = getProp(props, "mode"),
    };
}

BedrockBlock TestBlockTypeConverter::convertTyped(const std::string& /*id*/, const JavaTestBlockProperties& /*properties*/) const {
    BedrockTestBlockProperties state{};
    return toBedrockBlock("minecraft:unknown", state);
}

BedrockBlock TestBlockTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTestBlockProperties::fromMap(properties));
}
