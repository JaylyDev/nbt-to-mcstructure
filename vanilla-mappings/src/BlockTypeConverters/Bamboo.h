#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBambooStalkProperties {
    std::string age;
    std::string leaves;
    std::string stage;

    static JavaBambooStalkProperties fromMap(const JavaPropertiesMap& props);
};

class BambooStalkTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBambooStalkProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
