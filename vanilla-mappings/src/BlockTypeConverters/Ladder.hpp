#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLadderProperties {
    std::string facing;
    std::string waterlogged;

    static JavaLadderProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockLadderProperties = LadderStates;

class LadderTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLadderProperties& /*properties*/) const {
        BedrockLadderProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLadderProperties::fromMap(properties));
    }
};
