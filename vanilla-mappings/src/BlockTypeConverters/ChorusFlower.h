#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaChorusFlowerProperties {
    std::string age;

    static JavaChorusFlowerProperties fromMap(const JavaPropertiesMap& props);
};

class ChorusFlowerTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaChorusFlowerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
