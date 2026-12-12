#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSeaPickleProperties {
    std::string pickles;
    std::string waterlogged;

    static JavaSeaPickleProperties fromMap(const JavaPropertiesMap& props);
};

class SeaPickleTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSeaPickleProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
