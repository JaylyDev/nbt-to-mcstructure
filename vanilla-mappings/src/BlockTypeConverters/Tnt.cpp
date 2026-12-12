#include "BlockTypeConverters/Tnt.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTntProperties = TntStates;
}

JavaTntProperties JavaTntProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .unstable = getProp(props, "unstable"),
    };
}

BedrockBlock TntTypeConverter::convertTyped(const std::string& id, const JavaTntProperties& /*properties*/) const {
    BedrockTntProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TntTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTntProperties::fromMap(properties));
}
