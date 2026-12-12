#include "BlockTypeConverters/WeepingVines.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockWeepingVinesProperties = WeepingVinesStates;
}

JavaWeepingVinesProperties JavaWeepingVinesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .age = getProp(props, "age"),
    };
}

BedrockBlock WeepingVinesTypeConverter::convertTyped(const std::string& id, const JavaWeepingVinesProperties& properties) const {
    BedrockWeepingVinesProperties states{};
    if (id == "minecraft:weeping_vines_plant") {
        states.weeping_vines_age = 0;
        return toBedrockBlock("minecraft:weeping_vines", states);
    }

    states.weeping_vines_age = properties.age.empty() ? IntRange<0, 25>(0) : parseIntRange<0, 25>(properties.age);
    return toBedrockBlock(id, states);
}

BedrockBlock WeepingVinesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWeepingVinesProperties::fromMap(properties));
}
