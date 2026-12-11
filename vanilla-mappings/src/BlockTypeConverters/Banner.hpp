#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaBannerProperties {
    std::string rotation;

    static JavaBannerProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "rotation", "0"),
        };
    }
};

using BedrockBannerProperties = StandingBannerStates;

class BannerTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& /*id*/, const JavaBannerProperties& properties) const {
        BedrockBannerProperties states;
        // implement
        states.ground_sign_direction = parseIntRange<0, 15>(properties.rotation);
        return toBedrockBlock("minecraft:standing_banner", states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBannerProperties::fromMap(properties));
    }
};
