#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBeetrootProperties {
    std::string age;

    static JavaBeetrootProperties fromMap(const JavaPropertiesMap& props);
};

class BeetrootTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBeetrootProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
