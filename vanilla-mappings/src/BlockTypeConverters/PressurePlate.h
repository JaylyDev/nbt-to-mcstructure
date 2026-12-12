#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaPressurePlateProperties {
    std::string powered;

    static JavaPressurePlateProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaWeightedPressurePlateProperties {
    std::string power;

    static JavaWeightedPressurePlateProperties fromMap(const JavaPropertiesMap& props);
};

class PressurePlateTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPressurePlateProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

class WeightedPressurePlateTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeightedPressurePlateProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
