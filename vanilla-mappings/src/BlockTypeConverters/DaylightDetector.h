#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaDaylightDetectorProperties {
    std::string inverted;
    std::string power;

    static JavaDaylightDetectorProperties fromMap(const JavaPropertiesMap& props);
};

class DaylightDetectorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDaylightDetectorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
