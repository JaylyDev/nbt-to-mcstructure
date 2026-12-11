#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaKelpProperties {
    std::string age;

    static JavaKelpProperties fromMap(const JavaPropertiesMap& props);
};

class KelpTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaKelpProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
