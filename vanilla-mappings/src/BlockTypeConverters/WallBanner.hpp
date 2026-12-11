#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWallBannerProperties {
    std::string facing;

    static JavaWallBannerProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
        };
    }
};

using BedrockWallBannerProperties = WallBannerStates;

class WallBannerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& /*id*/, const JavaWallBannerProperties& properties) const {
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

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWallBannerProperties::fromMap(properties));
    }
};
