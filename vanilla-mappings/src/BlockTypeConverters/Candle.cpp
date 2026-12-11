#include "BlockTypeConverters/Candle.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockCandleProperties = BlackCandleStates;
}

JavaCandleProperties JavaCandleProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "candles", "1"),
        getProp(props, "lit", "false"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CandleTypeConverter::convertTyped(const std::string& id, const JavaCandleProperties& properties) const {
    BedrockCandleProperties state;
    state.candles = IntRange<0, 3>::fromRuntime(std::stoi(properties.candles) - 1);
    state.lit = (properties.lit == "true");
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CandleTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCandleProperties::fromMap(properties));
}
