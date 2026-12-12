#include "BlockTypeConverters/SnowLayer.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockSnowLayerProperties = SnowLayerStates;
}

JavaSnowLayerProperties JavaSnowLayerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "layers", "1"),
    };
}

BedrockBlock SnowLayerTypeConverter::convertTyped(const std::string& /*id*/, const JavaSnowLayerProperties& properties) const {
    BedrockSnowLayerProperties state{};
    const int layersVal = properties.layers.empty()
        ? 1
        : parseIntRange<1, 8>(properties.layers).value();
    state.covered_bit = false;
    state.height = IntRange<0, 7>::fromRuntime(layersVal - 1);
    return toBedrockBlock("minecraft:snow_layer", state);
}

BedrockBlock SnowLayerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSnowLayerProperties::fromMap(properties));
}
