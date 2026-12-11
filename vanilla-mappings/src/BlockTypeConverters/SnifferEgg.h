#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSnifferEggProperties {
    std::string hatch;

    static JavaSnifferEggProperties fromMap(const JavaPropertiesMap& props);
};

class SnifferEggTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSnifferEggProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
