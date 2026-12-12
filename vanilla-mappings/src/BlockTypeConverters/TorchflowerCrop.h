#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTorchflowerCropProperties {
    std::string age;

    static JavaTorchflowerCropProperties fromMap(const JavaPropertiesMap& props);
};

class TorchflowerCropTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTorchflowerCropProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
