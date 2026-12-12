#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCoralFanProperties {
    std::string waterlogged;

    static JavaCoralFanProperties fromMap(const JavaPropertiesMap& props);
};

class CoralFanTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCoralFanProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
