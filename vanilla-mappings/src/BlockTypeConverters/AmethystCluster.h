#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaAmethystClusterProperties {
    std::string facing;
    std::string waterlogged;

    static JavaAmethystClusterProperties fromMap(const JavaPropertiesMap& props);
};

class AmethystClusterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaAmethystClusterProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
