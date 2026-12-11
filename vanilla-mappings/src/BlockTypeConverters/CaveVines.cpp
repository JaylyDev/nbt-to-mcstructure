#include "BlockTypeConverters/CaveVines.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockCaveVinesProperties = CaveVinesStates;
}

JavaCaveVinesProperties JavaCaveVinesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
        getProp(props, "berries", "false"),
    };
}

BedrockBlock CaveVinesTypeConverter::convertTyped(const std::string& id, const JavaCaveVinesProperties& properties) const {
    BedrockCaveVinesProperties state;
    state.growing_plant_age = parseIntRange<0, 25>(properties.age);
    // implement
    if (properties.berries == "true") {
        return toBedrockBlock("minecraft:cave_vines_head_with_berries", state);
    }
    return toBedrockBlock(id, state);
}

BedrockBlock CaveVinesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCaveVinesProperties::fromMap(properties));
}
