#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWeepingVinesProperties {
    std::string age;

    static JavaWeepingVinesProperties fromMap(const JavaPropertiesMap& props);
};

class WeepingVinesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeepingVinesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
