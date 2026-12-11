#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBrewingStandProperties {
    std::string has_bottle_0;
    std::string has_bottle_1;
    std::string has_bottle_2;

    static JavaBrewingStandProperties fromMap(const JavaPropertiesMap& props);
};

class BrewingStandTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBrewingStandProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
