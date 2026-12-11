#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSculkShriekerProperties {
    std::string can_summon;
    std::string shrieking;
    std::string waterlogged;

    static JavaSculkShriekerProperties fromMap(const JavaPropertiesMap& props);
};

class SculkShriekerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkShriekerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
