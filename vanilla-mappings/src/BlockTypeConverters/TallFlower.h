#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTallFlowerProperties {
    std::string half;

    static JavaTallFlowerProperties fromMap(const JavaPropertiesMap& props);
};

class TallFlowerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTallFlowerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
