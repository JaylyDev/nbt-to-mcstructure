#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaHayProperties {
    std::string axis;

    static JavaHayProperties fromMap(const JavaPropertiesMap& props);
};

class HayTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHayProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
