#include "BlockTypeConverters/TallSeagrass.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTallSeagrassProperties = EmptyStates;
}

JavaTallSeagrassProperties JavaTallSeagrassProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .half = getProp(props, "half"),
    };
}

BedrockBlock TallSeagrassTypeConverter::convertTyped(const std::string& id, const JavaTallSeagrassProperties& /*properties*/) const {
    BedrockTallSeagrassProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TallSeagrassTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTallSeagrassProperties::fromMap(properties));
}
