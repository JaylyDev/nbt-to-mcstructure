#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaEnderChestProperties {
    std::string facing;
    std::string waterlogged;

    static JavaEnderChestProperties fromMap(const JavaPropertiesMap& props);
};

class EnderChestTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaEnderChestProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
