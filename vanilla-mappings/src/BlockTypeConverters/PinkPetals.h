#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPinkPetalsProperties {
    std::string facing;
    std::string flower_amount;

    static JavaPinkPetalsProperties fromMap(const JavaPropertiesMap& props);
};

class PinkPetalsTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPinkPetalsProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
