#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaFurnaceProperties {
    std::string facing;
    std::string lit;

    static JavaFurnaceProperties fromMap(const JavaPropertiesMap& props);
};

class FurnaceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFurnaceProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
