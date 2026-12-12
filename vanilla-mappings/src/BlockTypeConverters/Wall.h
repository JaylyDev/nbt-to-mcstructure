#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWallProperties {
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string waterlogged;
    std::string west;

    static JavaWallProperties fromMap(const JavaPropertiesMap& props);
};

class WallTypeConverter : public BlockTypeConverterBase {
public:
    static std::string mapConnection(const std::string& side);
    BedrockBlock convertTyped(const std::string& id, const JavaWallProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
