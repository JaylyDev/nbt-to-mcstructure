#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBigDripleafStemProperties {
    std::string facing;
    std::string waterlogged;

    static JavaBigDripleafStemProperties fromMap(const JavaPropertiesMap& props);
};

class BigDripleafStemTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBigDripleafStemProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
