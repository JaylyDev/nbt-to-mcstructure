#include "BlockTypeConverters/SculkShrieker.h"

#include "Data/VanillaData.h"

using BedrockSculkShriekerProperties = SculkShriekerStates;

JavaSculkShriekerProperties JavaSculkShriekerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "can_summon"),
        getProp(props, "shrieking"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock SculkShriekerTypeConverter::convertTyped(const std::string& id, const JavaSculkShriekerProperties& properties) const {
    BedrockSculkShriekerProperties state{};
    state.active = (properties.shrieking == "true");
    state.can_summon = (properties.can_summon == "true");
    return toBedrockBlock(id, state);
}

BedrockBlock SculkShriekerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSculkShriekerProperties::fromMap(properties));
}
