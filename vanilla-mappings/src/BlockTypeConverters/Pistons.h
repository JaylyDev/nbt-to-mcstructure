#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPistonProperties {
    std::string facing;
    std::string type;
    std::string short_;
    std::string extended;

    static JavaPistonProperties fromMap(const JavaPropertiesMap& props);
};

class PistonTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPistonProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
