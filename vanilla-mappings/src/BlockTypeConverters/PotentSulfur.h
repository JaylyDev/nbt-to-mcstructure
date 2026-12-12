#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPotentSulfurProperties {
    std::string potent_sulfur_state;

    static JavaPotentSulfurProperties fromMap(const JavaPropertiesMap& props);
};

class PotentSulfurTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPotentSulfurProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
