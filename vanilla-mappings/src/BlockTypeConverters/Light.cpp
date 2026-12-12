#include "BlockTypeConverters/Light.h"

#include "Data/VanillaData.h"

using BedrockLightProperties = EmptyStates;

JavaLightProperties JavaLightProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "level", "0"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock LightTypeConverter::convertTyped(const std::string& /*id*/, const JavaLightProperties& properties) const {
    const int levelVal = properties.level.empty() ? 0 : parseIntRange<0, 15>(properties.level).value();
    BedrockLightProperties state{};
    return toBedrockBlock("minecraft:light_block_" + std::to_string(levelVal), state);
}

BedrockBlock LightTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLightProperties::fromMap(properties));
}
