#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaWitherSkullProperties {
    std::string powered;
    std::string rotation;

    static JavaWitherSkullProperties fromMap(const JavaPropertiesMap& props);
};

class WitherSkullTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWitherSkullProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
