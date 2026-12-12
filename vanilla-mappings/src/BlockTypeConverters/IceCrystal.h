#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaIceCrystalProperties {
    std::string facing;
    std::string waterlogged;

    static JavaIceCrystalProperties fromMap(const JavaPropertiesMap& props);
};

class IceCrystalTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaIceCrystalProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
