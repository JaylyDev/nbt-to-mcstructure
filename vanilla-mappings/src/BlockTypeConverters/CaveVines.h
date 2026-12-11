#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCaveVinesProperties {
    std::string age;
    std::string berries;

    static JavaCaveVinesProperties fromMap(const JavaPropertiesMap& props);
};

class CaveVinesTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCaveVinesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
