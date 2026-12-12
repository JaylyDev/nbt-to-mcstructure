#include "BlockTypeConverters/Campfire.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCampfireProperties = CampfireStates;
}

JavaCampfireProperties JavaCampfireProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "lit", "true"),
        getProp(props, "signal_fire", "false"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CampfireTypeConverter::convertTyped(const std::string& id, const JavaCampfireProperties& properties) const {
    BedrockCampfireProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    state.extinguished = false;

    // lit is false if extinguished is true
    if (properties.lit == "false") {
        state.extinguished = true;
    }

    return toBedrockBlock(id, state);
}

BedrockBlock CampfireTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCampfireProperties::fromMap(properties));
}
