#include "BlockTypeConverters/NetherWart.h"

#include "Data/VanillaData.h"

using BedrockNetherWartProperties = NetherWartStates;

JavaNetherWartProperties JavaNetherWartProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock NetherWartTypeConverter::convertTyped(const std::string& id, const JavaNetherWartProperties& /*properties*/) const {
    BedrockNetherWartProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock NetherWartTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaNetherWartProperties::fromMap(properties));
}
