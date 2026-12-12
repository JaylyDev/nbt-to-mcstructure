#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCandleCakeProperties {
    std::string lit;

    static JavaCandleCakeProperties fromMap(const JavaPropertiesMap& props);
};

class CandleCakeTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCandleCakeProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
