#include "BlockTypeConverters/Leaves.h"

#include "Data/VanillaData.h"

using BedrockLeavesProperties = AcaciaLeavesStates;

JavaLeavesProperties JavaLeavesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "distance"),
        getProp(props, "persistent"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock LeavesTypeConverter::convertTyped(const std::string& id, const JavaLeavesProperties& properties) const {
    BedrockLeavesProperties states{};
    states.persistent_bit = (properties.persistent == "true");
    states.update_bit = false;

    if (id == "minecraft:flowering_azalea_leaves") {
        return toBedrockBlock("minecraft:flowering_azalea", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock LeavesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLeavesProperties::fromMap(properties));
}
