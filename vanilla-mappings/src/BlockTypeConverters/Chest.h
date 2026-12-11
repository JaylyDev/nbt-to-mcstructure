#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaChestProperties fromMap(const JavaPropertiesMap& props);
};

class ChestTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaChestProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
