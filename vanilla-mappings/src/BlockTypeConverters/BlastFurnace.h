#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBlastFurnaceProperties {
    std::string facing;
    std::string lit;

    static JavaBlastFurnaceProperties fromMap(const JavaPropertiesMap& props);
};

class BlastFurnaceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBlastFurnaceProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
