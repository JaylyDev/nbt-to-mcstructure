#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaInfestedRotatedPillarProperties {
    std::string axis;

    static JavaInfestedRotatedPillarProperties fromMap(const JavaPropertiesMap& props);
};

class InfestedRotatedPillarTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaInfestedRotatedPillarProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
