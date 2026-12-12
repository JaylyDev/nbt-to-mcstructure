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

BedrockBlock ScaffoldingTypeConverter::convertTyped(const std::string& id, const JavaScaffoldingProperties& properties) const {
    BedrockScaffoldingProperties state{};
    state.bottom = (properties.bottom == "true");
    state.stability = properties.distance.empty() ? IntRange<0, 7>{0} : parseIntRange<0, 7>(properties.distance);
    state.stability_check = true;
    return toBedrockBlock(id, state);
}

BedrockBlock ScaffoldingTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaScaffoldingProperties::fromMap(properties));
}
