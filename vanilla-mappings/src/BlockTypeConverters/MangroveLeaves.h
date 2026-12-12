#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaMangroveLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaMangroveLeavesProperties fromMap(const JavaPropertiesMap& props);
};

class MangroveLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMangroveLeavesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
