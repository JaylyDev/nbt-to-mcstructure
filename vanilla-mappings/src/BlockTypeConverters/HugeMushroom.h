#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaHugeMushroomProperties {
    std::string down;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string west;

    static JavaHugeMushroomProperties fromMap(const JavaPropertiesMap& props);
};

class HugeMushroomTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHugeMushroomProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
