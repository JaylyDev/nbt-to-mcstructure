#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCampfireProperties {
    std::string facing;
    std::string lit;
    std::string signal_fire;
    std::string waterlogged;

    static JavaCampfireProperties fromMap(const JavaPropertiesMap& props);
};

class CampfireTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCampfireProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
