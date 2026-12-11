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
    BedrockBlock convertTyped(const std::string& id, const JavaWallBannerProperties& /*properties*/) const {
        BedrockWallBannerProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWallBannerProperties::fromMap(properties));
    }
};
