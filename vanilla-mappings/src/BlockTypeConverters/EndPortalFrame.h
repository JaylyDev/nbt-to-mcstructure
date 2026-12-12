#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaEndPortalFrameProperties {
    std::string eye;
    std::string facing;

    static JavaEndPortalFrameProperties fromMap(const JavaPropertiesMap& props);
};

class EndPortalFrameTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaEndPortalFrameProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
