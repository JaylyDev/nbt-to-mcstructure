#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRotatedPillarProperties {
    std::string axis;

    static JavaRotatedPillarProperties fromMap(const JavaPropertiesMap& props);
};

class RotatedPillarTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRotatedPillarProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
