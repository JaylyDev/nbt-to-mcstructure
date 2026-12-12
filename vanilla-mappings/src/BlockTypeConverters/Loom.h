#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLoomProperties {
    std::string facing;

    static JavaLoomProperties fromMap(const JavaPropertiesMap& props);
};

class LoomTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLoomProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
