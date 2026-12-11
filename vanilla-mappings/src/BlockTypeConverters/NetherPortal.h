#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaNetherPortalProperties {
    std::string axis;

    static JavaNetherPortalProperties fromMap(const JavaPropertiesMap& props);
};

class NetherPortalTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaNetherPortalProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
