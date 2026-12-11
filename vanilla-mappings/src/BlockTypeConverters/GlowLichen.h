#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaGlowLichenProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaGlowLichenProperties fromMap(const JavaPropertiesMap& props);
};

class GlowLichenTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaGlowLichenProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
