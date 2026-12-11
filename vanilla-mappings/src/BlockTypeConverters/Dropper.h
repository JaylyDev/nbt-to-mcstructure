#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaDropperProperties {
    std::string facing;
    std::string triggered;

    static JavaDropperProperties fromMap(const JavaPropertiesMap& props);
};

class DropperTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDropperProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
