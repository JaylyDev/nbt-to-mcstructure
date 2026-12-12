#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSmallDripleafProperties {
    std::string facing;
    std::string half;
    std::string waterlogged;

    static JavaSmallDripleafProperties fromMap(const JavaPropertiesMap& props);
};

class SmallDripleafTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSmallDripleafProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
