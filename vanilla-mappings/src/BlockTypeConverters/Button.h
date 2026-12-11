#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaButtonProperties {
    std::string face;
    std::string facing;
    std::string powered;

    static JavaButtonProperties fromMap(const JavaPropertiesMap& props);
};

class ButtonTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaButtonProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
