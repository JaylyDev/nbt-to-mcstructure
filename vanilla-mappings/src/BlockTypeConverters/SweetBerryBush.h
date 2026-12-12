#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSweetBerryBushProperties {
    std::string age;

    static JavaSweetBerryBushProperties fromMap(const JavaPropertiesMap& props);
};

class SweetBerryBushTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSweetBerryBushProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
