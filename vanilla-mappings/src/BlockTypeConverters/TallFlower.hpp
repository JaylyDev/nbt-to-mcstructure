#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTallFlowerProperties {
    std::string half;

    static JavaTallFlowerProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .half = getProp(props, "half"),
        };
    }
};

using BedrockTallFlowerProperties = LilacStates;

class TallFlowerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTallFlowerProperties& /*properties*/) const {
        BedrockTallFlowerProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTallFlowerProperties::fromMap(properties));
    }
};
