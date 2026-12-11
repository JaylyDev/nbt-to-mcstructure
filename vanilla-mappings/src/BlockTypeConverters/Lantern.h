#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLanternProperties {
    std::string hanging;
    std::string waterlogged;

    static JavaLanternProperties fromMap(const JavaPropertiesMap& props);
};

class LanternTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLanternProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
