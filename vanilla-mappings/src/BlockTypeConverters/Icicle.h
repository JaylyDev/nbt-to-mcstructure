#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaIcicleProperties {
    std::string attached;
    std::string thickness;
    std::string vertical_direction;
    std::string waterlogged;

    static JavaIcicleProperties fromMap(const JavaPropertiesMap& props);
};

class IcicleTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaIcicleProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
