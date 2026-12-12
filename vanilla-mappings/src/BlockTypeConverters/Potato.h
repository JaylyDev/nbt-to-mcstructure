#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPotatoProperties {
    std::string age;

    static JavaPotatoProperties fromMap(const JavaPropertiesMap& props);
};

class PotatoTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPotatoProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
