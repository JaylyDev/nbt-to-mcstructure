#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCactusProperties {
    std::string age;

    static JavaCactusProperties fromMap(const JavaPropertiesMap& props);
};

class CactusTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCactusProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
