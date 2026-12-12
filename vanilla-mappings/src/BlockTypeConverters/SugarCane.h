#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSugarCaneProperties {
    std::string age;

    static JavaSugarCaneProperties fromMap(const JavaPropertiesMap& props);
};

class SugarCaneTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSugarCaneProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
