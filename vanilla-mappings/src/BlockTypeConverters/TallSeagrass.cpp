#include "BlockTypeConverters/TallSeagrass.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTallSeagrassProperties = SeagrassStates;
}

JavaTallSeagrassProperties JavaTallSeagrassProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .half = getProp(props, "half"),
    };
}

BedrockBlock TallSeagrassTypeConverter::convertTyped(const std::string& /*id*/, const JavaTallSeagrassProperties& properties) const {
    BedrockTallSeagrassProperties state{};
    state.sea_grass_type = (properties.half == "upper") ? "double_top" : "double_bot";
    return toBedrockBlock("minecraft:seagrass", state);
}

BedrockBlock TallSeagrassTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTallSeagrassProperties::fromMap(properties));
}
