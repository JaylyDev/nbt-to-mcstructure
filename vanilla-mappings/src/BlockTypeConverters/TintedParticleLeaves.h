#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTintedParticleLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaTintedParticleLeavesProperties fromMap(const JavaPropertiesMap& props);
};

class TintedParticleLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTintedParticleLeavesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
