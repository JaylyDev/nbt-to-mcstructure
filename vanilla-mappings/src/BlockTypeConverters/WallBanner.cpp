#include "BlockTypeConverters/WallBanner.h"
#include "Data/VanillaData.h"

namespace {
using BedrockWallBannerProperties = WallBannerStates;
}

JavaWallBannerProperties JavaWallBannerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
    };
}

BedrockBlock WallBannerTypeConverter::convertTyped(const std::string& /*id*/, const JavaWallBannerProperties& properties) const {
    BedrockWallBannerProperties state{};
    state.facing_direction = 0;
    if (properties.facing == "north") {
        state.facing_direction = 2;
    } else if (properties.facing == "south") {
        state.facing_direction = 3;
    } else if (properties.facing == "west") {
        state.facing_direction = 4;
    } else if (properties.facing == "east") {
        state.facing_direction = 5;
    }
    return toBedrockBlock("minecraft:wall_banner", state);
}

BedrockBlock WallBannerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWallBannerProperties::fromMap(properties));
}
