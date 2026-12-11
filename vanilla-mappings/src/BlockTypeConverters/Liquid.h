#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLiquidProperties {
    std::string level;

    static JavaLiquidProperties fromMap(const JavaPropertiesMap& props);
};

class LiquidTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLiquidProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
