#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaParticleLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaParticleLeavesProperties fromMap(const JavaPropertiesMap& props);
};

class ParticleLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaParticleLeavesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
