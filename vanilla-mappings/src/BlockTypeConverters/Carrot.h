#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCarrotProperties {
    std::string age;

    static JavaCarrotProperties fromMap(const JavaPropertiesMap& props);
};

class CarrotTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCarrotProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
