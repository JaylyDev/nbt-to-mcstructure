#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLeafLitterProperties {
    std::string facing;
    std::string segment_amount;

    static JavaLeafLitterProperties fromMap(const JavaPropertiesMap& props);
};

class LeafLitterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLeafLitterProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
