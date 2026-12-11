#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaHopperProperties {
    std::string enabled;
    std::string facing;

    static JavaHopperProperties fromMap(const JavaPropertiesMap& props);
};

class HopperTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHopperProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
