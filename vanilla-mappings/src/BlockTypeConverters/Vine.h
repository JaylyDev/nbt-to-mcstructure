#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaVineProperties {
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string west;

    static JavaVineProperties fromMap(const JavaPropertiesMap& props);
};

class VineTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaVineProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
