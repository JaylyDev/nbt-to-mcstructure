#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCopperGolemStatueProperties {
    std::string copper_golem_pose;
    std::string facing;
    std::string waterlogged;

    static JavaCopperGolemStatueProperties fromMap(const JavaPropertiesMap& props);
};

class CopperGolemStatueTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCopperGolemStatueProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
