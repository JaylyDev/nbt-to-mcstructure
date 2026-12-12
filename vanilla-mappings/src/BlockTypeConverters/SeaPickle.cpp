#include "BlockTypeConverters/SeaPickle.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockSeaPickleProperties = SeaPickleStates;

JavaSeaPickleProperties JavaSeaPickleProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "pickles"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock SeaPickleTypeConverter::convertTyped(const std::string& id, const JavaSeaPickleProperties& properties) const {
    BedrockSeaPickleProperties state{};
    const int picklesVal = properties.pickles.empty() ? 1 : parseIntRange<1, 4>(properties.pickles).value();
    state.cluster_count = IntRange<0, 3>::fromRuntime(picklesVal - 1);
    state.dead_bit = (properties.waterlogged != "true");
    return toBedrockBlock(id, state);
}

BedrockBlock SeaPickleTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSeaPickleProperties::fromMap(properties));
}
