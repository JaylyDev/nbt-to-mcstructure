#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaMangrovePropaguleProperties {
    std::string age;
    std::string hanging;
    std::string stage;
    std::string waterlogged;

    static JavaMangrovePropaguleProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age"),
            getProp(props, "hanging"),
            getProp(props, "stage"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockMangrovePropaguleProperties = MangrovePropaguleStates;

class MangrovePropaguleTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMangrovePropaguleProperties& /*properties*/) const {
        BedrockMangrovePropaguleProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaMangrovePropaguleProperties::fromMap(properties));
    }
};
