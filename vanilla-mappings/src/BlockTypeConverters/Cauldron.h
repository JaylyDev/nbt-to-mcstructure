#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCauldronProperties {
    std::string level;

    static JavaCauldronProperties fromMap(const JavaPropertiesMap& props);
};

class CauldronTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCauldronProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
