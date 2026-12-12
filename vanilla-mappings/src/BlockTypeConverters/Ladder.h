#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLadderProperties {
    std::string facing;
    std::string waterlogged;

    static JavaLadderProperties fromMap(const JavaPropertiesMap& props);
};

class LadderTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLadderProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
