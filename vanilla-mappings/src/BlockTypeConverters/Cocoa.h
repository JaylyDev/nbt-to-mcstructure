#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCocoaProperties {
    std::string age;
    std::string facing;

    static JavaCocoaProperties fromMap(const JavaPropertiesMap& props);
};

class CocoaTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCocoaProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
