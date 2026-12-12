#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSnowLayerProperties {
    std::string layers;

    static JavaSnowLayerProperties fromMap(const JavaPropertiesMap& props);
};

class SnowLayerTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSnowLayerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
