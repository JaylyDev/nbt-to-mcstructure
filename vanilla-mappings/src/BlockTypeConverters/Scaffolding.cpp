#include "BlockTypeConverters/Scaffolding.h"

#include "Data/VanillaData.h"

using BedrockScaffoldingProperties = ScaffoldingStates;

JavaScaffoldingProperties JavaScaffoldingProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "bottom"),
        getProp(props, "distance"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock ScaffoldingTypeConverter::convertTyped(const std::string& id, const JavaScaffoldingProperties& /*properties*/) const {
    BedrockScaffoldingProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock ScaffoldingTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaScaffoldingProperties::fromMap(properties));
}
