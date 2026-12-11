#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaMangroveLeavesProperties {
    std::string distance;
    std::string persistent;
    std::string waterlogged;

    static JavaMangroveLeavesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "distance"),
            getProp(props, "persistent"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockMangroveLeavesProperties = MangroveLeavesStates;

class MangroveLeavesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMangroveLeavesProperties& /*properties*/) const {
        BedrockMangroveLeavesProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaMangroveLeavesProperties::fromMap(properties));
    }
};
