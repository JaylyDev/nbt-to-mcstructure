#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSaplingProperties {
    std::string stage;

    static JavaSaplingProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaBambooSaplingProperties {
    static JavaBambooSaplingProperties fromMap(const JavaPropertiesMap& props);
};

class SaplingTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSaplingProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

class BambooSaplingTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBambooSaplingProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
