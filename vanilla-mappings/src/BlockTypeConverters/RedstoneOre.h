#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRedstoneOreProperties {
    std::string lit;

    static JavaRedstoneOreProperties fromMap(const JavaPropertiesMap& props);
};

class RedstoneOreTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRedstoneOreProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
