#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTwistingVinesProperties {
    std::string age;

    static JavaTwistingVinesProperties fromMap(const JavaPropertiesMap& props);
};

class TwistingVinesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTwistingVinesProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
