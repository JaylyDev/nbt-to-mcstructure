#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaStairsProperties {
    std::string facing;
    std::string half;
    std::string shape;
    std::string waterlogged;

    static JavaStairsProperties fromMap(const JavaPropertiesMap& props);
};

class StairsTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStairsProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
