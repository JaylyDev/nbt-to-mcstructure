#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLightningRodProperties {
    std::string facing;
    std::string powered;
    std::string waterlogged;

    static JavaLightningRodProperties fromMap(const JavaPropertiesMap& props);
};

class LightningRodTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLightningRodProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
