#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSeaPickleProperties {
    std::string pickles;
    std::string waterlogged;

    static JavaSeaPickleProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "pickles"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockSeaPickleProperties = SeaPickleStates;

class SeaPickleTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSeaPickleProperties& /*properties*/) const {
        BedrockSeaPickleProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSeaPickleProperties::fromMap(properties));
    }
};
