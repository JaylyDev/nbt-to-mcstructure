#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTurtleEggProperties {
    std::string eggs;
    std::string hatch;

    static JavaTurtleEggProperties fromMap(const JavaPropertiesMap& props);
};

class TurtleEggTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTurtleEggProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
