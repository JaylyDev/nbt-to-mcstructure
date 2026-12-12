#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRespawnAnchorProperties {
    std::string charges;

    static JavaRespawnAnchorProperties fromMap(const JavaPropertiesMap& props);
};

class RespawnAnchorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRespawnAnchorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
