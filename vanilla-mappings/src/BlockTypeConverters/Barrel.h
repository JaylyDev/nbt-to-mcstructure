#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBarrelProperties {
    std::string facing;
    std::string open;

    static JavaBarrelProperties fromMap(const JavaPropertiesMap& props);
};

class BarrelTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBarrelProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
