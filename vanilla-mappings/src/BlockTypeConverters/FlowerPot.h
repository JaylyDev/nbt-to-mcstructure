#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaFlowerPotProperties {
    static JavaFlowerPotProperties fromMap(const JavaPropertiesMap& props);
};

class FlowerPotTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFlowerPotProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
