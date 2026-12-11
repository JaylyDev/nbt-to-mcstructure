#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaMossyCarpetProperties {
    std::string bottom;
    std::string east;
    std::string north;
    std::string south;
    std::string west;

    static JavaMossyCarpetProperties fromMap(const JavaPropertiesMap& props);
};

class MossyCarpetTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMossyCarpetProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
