#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaFlowerBedProperties {
    std::string facing;
    std::string flower_amount;

    static JavaFlowerBedProperties fromMap(const JavaPropertiesMap& props);
};

class FlowerBedTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFlowerBedProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
