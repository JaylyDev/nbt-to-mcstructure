#include "BlockTypeConverters/Light.h"

#include "Data/VanillaData.h"

using BedrockLightProperties = EmptyStates;

JavaLightProperties JavaLightProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "level", "0"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock LightTypeConverter::convertTyped(const std::string& id, const JavaLightProperties& /*properties*/) const {
    BedrockLightProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock LightTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLightProperties::fromMap(properties));
}
