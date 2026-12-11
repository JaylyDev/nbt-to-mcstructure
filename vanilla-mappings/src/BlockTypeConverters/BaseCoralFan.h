#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBaseCoralFanProperties {
    std::string waterlogged;

    static JavaBaseCoralFanProperties fromMap(const JavaPropertiesMap& props);
};

class BaseCoralFanTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBaseCoralFanProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
