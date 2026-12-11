#include "BlockTypeConverters/Kelp.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockKelpProperties = KelpStates;

JavaKelpProperties JavaKelpProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock KelpTypeConverter::convertTyped(const std::string& id, const JavaKelpProperties& properties) const {
    if (id == "minecraft:kelp_plant") {
        BedrockKelpProperties plantStates{};
        plantStates.kelp_age = 0;
        return toBedrockBlock("minecraft:kelp", plantStates);
    }

    BedrockKelpProperties states{};
    states.kelp_age = parseIntRange<0, 25>(properties.age);
    return toBedrockBlock(id, states);
}

BedrockBlock KelpTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaKelpProperties::fromMap(properties));
}
