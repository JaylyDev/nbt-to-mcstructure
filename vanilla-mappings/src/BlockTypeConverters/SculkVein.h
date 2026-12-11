#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSculkVeinProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaSculkVeinProperties fromMap(const JavaPropertiesMap& props);
};

class SculkVeinTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkVeinProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
