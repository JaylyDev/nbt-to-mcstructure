#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRedstoneTorchProperties {
    std::string lit;

    static JavaRedstoneTorchProperties fromMap(const JavaPropertiesMap& props);
};

class RedstoneTorchTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRedstoneTorchProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
