#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSkullProperties {
    static JavaSkullProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaWallSkullProperties {
    std::string facing;

    static JavaWallSkullProperties fromMap(const JavaPropertiesMap& props);
};

class SkullTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSkullProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

class WallSkullTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWallSkullProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
