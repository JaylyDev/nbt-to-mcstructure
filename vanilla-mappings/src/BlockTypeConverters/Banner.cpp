#include "BlockTypeConverters/Banner.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockBannerProperties = StandingBannerStates;
}

JavaBannerProperties JavaBannerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "rotation", "0"),
    };
}

BedrockBlock BannerTypeConverter::convertTyped(const std::string& /*id*/, const JavaBannerProperties& properties) const {
    BedrockBannerProperties states;
    // implement
    states.ground_sign_direction = parseIntRange<0, 15>(properties.rotation);
    return toBedrockBlock("minecraft:standing_banner", states);
}

BedrockBlock BannerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBannerProperties::fromMap(properties));
}
