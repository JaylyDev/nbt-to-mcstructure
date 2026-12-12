#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaMangrovePropaguleProperties {
    std::string age;
    std::string hanging;
    std::string stage;
    std::string waterlogged;

    static JavaMangrovePropaguleProperties fromMap(const JavaPropertiesMap& props);
};

class MangrovePropaguleTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMangrovePropaguleProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
