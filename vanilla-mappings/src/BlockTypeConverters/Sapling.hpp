#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSaplingProperties {
    std::string stage;

    static JavaSaplingProperties fromMap(const JavaPropertiesMap& props) {
        return {getProp(props, "stage", "0")};
    }
};

struct JavaBambooSaplingProperties {
    static JavaBambooSaplingProperties fromMap(const JavaPropertiesMap& /*props*/) {
        return {};
    }
};

using BedrockSaplingProperties = OakSaplingStates;
using BedrockBambooSaplingProperties = BambooSaplingStates;

class SaplingTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSaplingProperties& properties) const {
        BedrockSaplingProperties states{};
        states.age_bit = (properties.stage == "1");
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSaplingProperties::fromMap(properties));
    }
};

class BambooSaplingTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBambooSaplingProperties& /*properties*/) const {
        BedrockBambooSaplingProperties states{};
        states.age_bit = false;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBambooSaplingProperties::fromMap(properties));
    }
};
