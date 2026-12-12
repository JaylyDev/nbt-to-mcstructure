#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPumpkinProperties {
    static JavaPumpkinProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaJackOLanternProperties {
    std::string facing;

    static JavaJackOLanternProperties fromMap(const JavaPropertiesMap& props);
};

class PumpkinTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPumpkinProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

class JackOLanternTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaJackOLanternProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
