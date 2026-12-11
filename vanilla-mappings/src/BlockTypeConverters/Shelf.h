#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaShelfProperties {
    std::string facing;
    std::string powered;
    std::string side_chain;
    std::string waterlogged;

    static JavaShelfProperties fromMap(const JavaPropertiesMap& props);
};

class ShelfTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaShelfProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
