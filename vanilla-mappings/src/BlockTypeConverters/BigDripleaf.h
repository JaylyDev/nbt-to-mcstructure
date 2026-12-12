#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBigDripleafProperties {
    std::string facing;
    std::string tilt;
    std::string waterlogged;

    static JavaBigDripleafProperties fromMap(const JavaPropertiesMap& props);
};

class BigDripleafTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBigDripleafProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
