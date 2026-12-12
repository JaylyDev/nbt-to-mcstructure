#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSlabProperties {
    std::string type;
    std::string waterlogged;

    static JavaSlabProperties fromMap(const JavaPropertiesMap& props);
};

class SlabTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSlabProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
