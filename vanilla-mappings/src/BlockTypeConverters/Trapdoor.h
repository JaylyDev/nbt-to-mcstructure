#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTrapdoorProperties {
    std::string facing;
    std::string half;
    std::string open;
    std::string powered;
    std::string waterlogged;

    static JavaTrapdoorProperties fromMap(const JavaPropertiesMap& props);
};

class TrapdoorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTrapdoorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
