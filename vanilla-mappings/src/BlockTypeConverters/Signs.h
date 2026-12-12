#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCeilingHangingSignProperties {
    std::string attached;
    std::string rotation;
    std::string waterlogged;

    static JavaCeilingHangingSignProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaWallSignProperties {
    std::string facing;
    std::string waterlogged;

    static JavaWallSignProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaStandingSignProperties {
    std::string rotation;
    std::string waterlogged;

    static JavaStandingSignProperties fromMap(const JavaPropertiesMap& props);
};

struct JavaWallHangingSignProperties : JavaWallSignProperties {
    static JavaWallHangingSignProperties fromMap(const JavaPropertiesMap& props);
};

class CeilingHangingSignTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCeilingHangingSignProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

class WallHangingSignTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWallHangingSignProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

class WallSignTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWallSignProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};

class StandingSignTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStandingSignProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
