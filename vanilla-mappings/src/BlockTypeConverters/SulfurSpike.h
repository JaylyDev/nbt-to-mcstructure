#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSulfurSpikeProperties {
    std::string thickness;
    std::string vertical_direction;
    std::string waterlogged;

    static JavaSulfurSpikeProperties fromMap(const JavaPropertiesMap& props);
};

class SulfurSpikeTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSulfurSpikeProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
