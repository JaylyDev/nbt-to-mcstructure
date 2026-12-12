#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWallBannerProperties {
    std::string facing;

    static JavaWallBannerProperties fromMap(const JavaPropertiesMap& props);
};

class WallBannerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWallBannerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
