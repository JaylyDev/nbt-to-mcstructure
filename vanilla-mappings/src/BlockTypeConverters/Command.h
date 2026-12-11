#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCommandProperties {
    std::string conditional;
    std::string facing;

    static JavaCommandProperties fromMap(const JavaPropertiesMap& props);
};

class CommandTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCommandProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
