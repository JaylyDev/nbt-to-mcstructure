#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaMultifaceProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaMultifaceProperties fromMap(const JavaPropertiesMap& props);
};

class MultifaceTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMultifaceProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
