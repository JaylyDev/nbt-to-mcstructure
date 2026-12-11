#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTallSeagrassProperties {
    std::string half;

    static JavaTallSeagrassProperties fromMap(const JavaPropertiesMap& props);
};

class TallSeagrassTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTallSeagrassProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
