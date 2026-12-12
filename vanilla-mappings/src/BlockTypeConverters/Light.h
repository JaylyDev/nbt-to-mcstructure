#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLightProperties {
    std::string level;
    std::string waterlogged;

    static JavaLightProperties fromMap(const JavaPropertiesMap& props);
};

class LightTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLightProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
