#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPointedDripstoneProperties {
    std::string thickness;
    std::string vertical_direction;
    std::string waterlogged;

    static JavaPointedDripstoneProperties fromMap(const JavaPropertiesMap& props);
};

class PointedDripstoneTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPointedDripstoneProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
