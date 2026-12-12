#include "BlockTypeConverters/CopperGolemStatue.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCopperGolemStatueProperties = CopperGolemStatueStates;
}

JavaCopperGolemStatueProperties JavaCopperGolemStatueProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "copper_golem_pose", "standing"),
        getProp(props, "facing", "south"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CopperGolemStatueTypeConverter::convertTyped(const std::string& id, const JavaCopperGolemStatueProperties& properties) const {
    BedrockCopperGolemStatueProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    return toBedrockBlock(id, state);
}

BedrockBlock CopperGolemStatueTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCopperGolemStatueProperties::fromMap(properties));
}
