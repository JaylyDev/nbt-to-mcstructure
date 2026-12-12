#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLeverProperties {
    std::string face;
    std::string facing;
    std::string powered;

    static JavaLeverProperties fromMap(const JavaPropertiesMap& props);
};

class LeverTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLeverProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
