#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBedProperties {
    std::string facing;
    std::string part;
    std::string occupied;

    static JavaBedProperties fromMap(const JavaPropertiesMap& props);
};

class BedTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBedProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
