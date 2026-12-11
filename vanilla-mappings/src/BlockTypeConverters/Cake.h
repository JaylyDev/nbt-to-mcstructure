#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCakeProperties {
    std::string bites;

    static JavaCakeProperties fromMap(const JavaPropertiesMap& props);
};

class CakeTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCakeProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
