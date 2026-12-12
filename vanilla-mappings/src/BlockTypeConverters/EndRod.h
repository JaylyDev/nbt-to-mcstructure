#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaEndRodProperties {
    std::string facing;

    static JavaEndRodProperties fromMap(const JavaPropertiesMap& props);
};

class EndRodTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaEndRodProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
