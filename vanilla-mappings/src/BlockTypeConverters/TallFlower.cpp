#include "BlockTypeConverters/TallFlower.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTallFlowerProperties = LilacStates;
}

JavaTallFlowerProperties JavaTallFlowerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .half = getProp(props, "half"),
    };
}

BedrockBlock TallFlowerTypeConverter::convertTyped(const std::string& id, const JavaTallFlowerProperties& /*properties*/) const {
    BedrockTallFlowerProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TallFlowerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTallFlowerProperties::fromMap(properties));
}
