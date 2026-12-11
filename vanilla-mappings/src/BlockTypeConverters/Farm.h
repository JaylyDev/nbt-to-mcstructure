#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaFarmProperties {
    std::string moisture;

    static JavaFarmProperties fromMap(const JavaPropertiesMap& props);
};

class FarmTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFarmProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
