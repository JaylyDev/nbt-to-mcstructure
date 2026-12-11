#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTorchProperties {
    std::string facing;
    std::string lit;

    static JavaTorchProperties fromMap(const JavaPropertiesMap& props);
};

class TorchTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTorchProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
