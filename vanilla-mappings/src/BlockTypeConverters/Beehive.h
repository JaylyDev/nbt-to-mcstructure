#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBeehiveProperties {
    std::string facing;
    std::string honey_level;

    static JavaBeehiveProperties fromMap(const JavaPropertiesMap& props);
};

class BeehiveTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBeehiveProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
