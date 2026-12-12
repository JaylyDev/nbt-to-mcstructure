#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCaveVinesPlantProperties {
    std::string berries;

    static JavaCaveVinesPlantProperties fromMap(const JavaPropertiesMap& props);
};

class CaveVinesPlantTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCaveVinesPlantProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
