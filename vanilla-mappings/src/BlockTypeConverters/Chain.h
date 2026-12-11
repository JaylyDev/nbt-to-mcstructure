#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaChainProperties {
    std::string axis;
    std::string waterlogged;

    static JavaChainProperties fromMap(const JavaPropertiesMap& props);
};

class ChainTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaChainProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
