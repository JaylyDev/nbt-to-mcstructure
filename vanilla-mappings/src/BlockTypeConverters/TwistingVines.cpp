#include "BlockTypeConverters/TwistingVines.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockTwistingVinesProperties = TwistingVinesStates;
}

JavaTwistingVinesProperties JavaTwistingVinesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .age = getProp(props, "age"),
    };
}

BedrockBlock TwistingVinesTypeConverter::convertTyped(const std::string& id, const JavaTwistingVinesProperties& properties) const {
    BedrockTwistingVinesProperties states{};
    if (id == "minecraft:twisting_vines_plant") {
        states.twisting_vines_age = 0;
        return toBedrockBlock("minecraft:twisting_vines", states);
    }

    states.twisting_vines_age = properties.age.empty() ? IntRange<0, 25>(0) : parseIntRange<0, 25>(properties.age);
    return toBedrockBlock(id, states);
}

BedrockBlock TwistingVinesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTwistingVinesProperties::fromMap(properties));
}
