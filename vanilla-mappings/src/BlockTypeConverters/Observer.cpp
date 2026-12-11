#include "BlockTypeConverters/Observer.h"

#include "Data/VanillaData.h"

using BedrockObserverProperties = ObserverStates;

JavaObserverProperties JavaObserverProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "powered"),
    };
}

BedrockBlock ObserverTypeConverter::convertTyped(const std::string& id, const JavaObserverProperties& /*properties*/) const {
    BedrockObserverProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock ObserverTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaObserverProperties::fromMap(properties));
}
