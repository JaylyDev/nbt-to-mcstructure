#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRailProperties {
    std::string shape;
    std::string waterlogged;
    std::string powered = "false";

    static JavaRailProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaDetectorRailProperties {
    std::string powered;
    std::string shape;
    std::string waterlogged;

    static JavaDetectorRailProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaPoweredRailProperties : JavaDetectorRailProperties {
    static JavaPoweredRailProperties fromMap(const JavaPropertiesMap& props);
};

class RailTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRailProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
