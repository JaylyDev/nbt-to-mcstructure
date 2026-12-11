#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSmallDripleafProperties {
    std::string facing;
    std::string half;
    std::string waterlogged;

    static JavaSmallDripleafProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "half"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockSmallDripleafProperties = EmptyStates;

class SmallDripleafTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSmallDripleafProperties& /*properties*/) const {
        BedrockSmallDripleafProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSmallDripleafProperties::fromMap(properties));
    }
};
