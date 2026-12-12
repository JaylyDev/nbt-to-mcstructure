#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRedstoneLampProperties {
    std::string lit;

    static JavaRedstoneLampProperties fromMap(const JavaPropertiesMap& props);
};

class RedstoneLampTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRedstoneLampProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
