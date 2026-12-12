#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBannerProperties {
    std::string rotation;

    static JavaBannerProperties fromMap(const JavaPropertiesMap& props);
};

class BannerTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBannerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
