#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaAttachedStemProperties {
    std::string facing;

    static JavaAttachedStemProperties fromMap(const JavaPropertiesMap& props);
};

class AttachedStemTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaAttachedStemProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
