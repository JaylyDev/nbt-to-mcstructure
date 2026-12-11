#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaDispenserProperties {
    std::string facing;
    std::string triggered;

    static JavaDispenserProperties fromMap(const JavaPropertiesMap& props);
};

class DispenserTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDispenserProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
