#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaUntintedParticleLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaUntintedParticleLeavesProperties fromMap(const JavaPropertiesMap& props);
};

class UntintedParticleLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaUntintedParticleLeavesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
