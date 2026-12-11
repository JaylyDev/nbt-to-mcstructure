#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCropProperties {
    std::string age;

    static JavaCropProperties fromMap(const JavaPropertiesMap& props);
};

class CropTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCropProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
