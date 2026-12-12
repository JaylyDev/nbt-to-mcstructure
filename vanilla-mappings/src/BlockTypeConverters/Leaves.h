#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaLeavesProperties fromMap(const JavaPropertiesMap& props);
};

class LeavesTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLeavesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
