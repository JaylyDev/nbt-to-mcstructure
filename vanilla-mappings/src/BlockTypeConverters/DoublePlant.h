#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaDoublePlantProperties {
    std::string half;

    static JavaDoublePlantProperties fromMap(const JavaPropertiesMap& props);
};

class DoublePlantTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDoublePlantProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
