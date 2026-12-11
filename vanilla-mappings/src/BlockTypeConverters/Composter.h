#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaComposterProperties {
    std::string level;

    static JavaComposterProperties fromMap(const JavaPropertiesMap& props);
};

class ComposterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaComposterProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
