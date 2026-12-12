#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSmokerProperties {
    std::string facing;
    std::string lit;

    static JavaSmokerProperties fromMap(const JavaPropertiesMap& props);
};

class SmokerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSmokerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
