#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaAnvilProperties {
    std::string facing;

    static JavaAnvilProperties fromMap(const JavaPropertiesMap& props);
};

class AnvilTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaAnvilProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
