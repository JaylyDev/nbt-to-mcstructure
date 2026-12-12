#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaShelfMushroomProperties {
    std::string age;
    std::string facing;

    static JavaShelfMushroomProperties fromMap(const JavaPropertiesMap& props);
};

class ShelfMushroomTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaShelfMushroomProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
