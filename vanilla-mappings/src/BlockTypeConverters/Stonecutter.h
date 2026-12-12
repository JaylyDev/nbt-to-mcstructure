#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaStonecutterProperties {
    std::string facing;

    static JavaStonecutterProperties fromMap(const JavaPropertiesMap& props);
};

class StonecutterTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStonecutterProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
