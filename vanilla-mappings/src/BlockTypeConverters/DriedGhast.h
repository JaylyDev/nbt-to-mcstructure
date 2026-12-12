#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaDriedGhastProperties {
    std::string facing;
    std::string hydration;
    std::string waterlogged;

    static JavaDriedGhastProperties fromMap(const JavaPropertiesMap& props);
};

class DriedGhastTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDriedGhastProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
