#include "BlockTypeConverters/WallBanner.h"
#include "BlockStateConverters/FacingDirection.h"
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
    state.facing_direction = FacingDirectionStateConverter::fromHorizontalFacing(properties.facing);
    return toBedrockBlock("minecraft:wall_banner", state);
}

BedrockBlock WallBannerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWallBannerProperties::fromMap(properties));
}
