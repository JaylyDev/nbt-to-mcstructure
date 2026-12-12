#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCrafterProperties {
    std::string crafting;
    std::string orientation;
    std::string triggered;

    static JavaCrafterProperties fromMap(const JavaPropertiesMap& props);
};

class CrafterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCrafterProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
