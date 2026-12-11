#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTrappedChestProperties {
    std::string type;
    std::string facing;
    std::string waterlogged;

    static JavaTrappedChestProperties fromMap(const JavaPropertiesMap& props);
};

class TrappedChestTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTrappedChestProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
