#include "BlockTypeConverters/SeaPickle.h"

#include "Data/VanillaData.h"

using BedrockSeaPickleProperties = SeaPickleStates;

JavaSeaPickleProperties JavaSeaPickleProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "pickles"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock SeaPickleTypeConverter::convertTyped(const std::string& id, const JavaSeaPickleProperties& /*properties*/) const {
    BedrockSeaPickleProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock SeaPickleTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSeaPickleProperties::fromMap(properties));
}
