#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBellProperties {
    std::string attachment;
    std::string facing;
    std::string powered;

    static JavaBellProperties fromMap(const JavaPropertiesMap& props);
};

class BellTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBellProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
