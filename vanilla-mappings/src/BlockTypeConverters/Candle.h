#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCandleProperties {
    std::string candles;
    std::string lit;
    std::string waterlogged;

    static JavaCandleProperties fromMap(const JavaPropertiesMap& props);
};

class CandleTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCandleProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
