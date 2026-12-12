#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaScaffoldingProperties {
    std::string bottom;
    std::string distance;
    std::string waterlogged;

    static JavaScaffoldingProperties fromMap(const JavaPropertiesMap& props);
};

class ScaffoldingTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaScaffoldingProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
