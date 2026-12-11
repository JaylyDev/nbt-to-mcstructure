#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCoralWallFanProperties {
    std::string facing;
    std::string waterlogged;

    static JavaCoralWallFanProperties fromMap(const JavaPropertiesMap& props);
};

class CoralWallFanTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCoralWallFanProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
