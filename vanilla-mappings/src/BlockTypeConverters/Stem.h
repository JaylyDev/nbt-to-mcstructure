#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaStemProperties {
    std::string age;

    static JavaStemProperties fromMap(const JavaPropertiesMap& props);
};

class StemTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStemProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
