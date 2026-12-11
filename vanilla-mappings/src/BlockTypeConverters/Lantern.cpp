#include "BlockTypeConverters/Lantern.h"

#include "Data/VanillaData.h"

using BedrockLanternProperties = LanternStates;

JavaLanternProperties JavaLanternProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "hanging"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock LanternTypeConverter::convertTyped(const std::string& id, const JavaLanternProperties& /*properties*/) const {
    BedrockLanternProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock LanternTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLanternProperties::fromMap(properties));
}
