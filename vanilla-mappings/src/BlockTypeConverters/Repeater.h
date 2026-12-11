#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRepeaterProperties {
    std::string delay;
    std::string facing;
    std::string locked;
    std::string powered;

    static JavaRepeaterProperties fromMap(const JavaPropertiesMap& props);
};

class RepeaterTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRepeaterProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
