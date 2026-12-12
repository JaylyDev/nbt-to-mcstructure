#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaComparatorProperties {
    std::string facing;
    std::string mode;
    std::string powered;

    static JavaComparatorProperties fromMap(const JavaPropertiesMap& props);
};

class ComparatorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaComparatorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
