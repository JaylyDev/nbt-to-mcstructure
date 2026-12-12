#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTntProperties {
    std::string unstable;

    static JavaTntProperties fromMap(const JavaPropertiesMap& props);
};

class TntTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTntProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
