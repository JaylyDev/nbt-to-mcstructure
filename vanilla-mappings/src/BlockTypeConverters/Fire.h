#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaFireProperties {
    std::string age;
    std::string east;
    std::string north;
    std::string south;
    std::string up;
    std::string west;

    static JavaFireProperties fromMap(const JavaPropertiesMap& props);
};

class FireTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFireProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
