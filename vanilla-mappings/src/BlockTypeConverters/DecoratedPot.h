#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaDecoratedPotProperties {
    std::string cracked;
    std::string facing;
    std::string waterlogged;

    static JavaDecoratedPotProperties fromMap(const JavaPropertiesMap& props);
};

class DecoratedPotTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDecoratedPotProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
