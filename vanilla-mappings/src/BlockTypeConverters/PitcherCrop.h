#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPitcherCropProperties {
    std::string age;
    std::string half;

    static JavaPitcherCropProperties fromMap(const JavaPropertiesMap& props);
};

class PitcherCropTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPitcherCropProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
