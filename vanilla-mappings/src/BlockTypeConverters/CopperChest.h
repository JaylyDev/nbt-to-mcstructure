#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCopperChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaCopperChestProperties fromMap(const JavaPropertiesMap& props);
};

class CopperChestTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCopperChestProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
