#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSnifferEggProperties {
    std::string hatch;

    static JavaSnifferEggProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "hatch"),
        };
    }
};

using BedrockSnifferEggProperties = SnifferEggStates;

class SnifferEggTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSnifferEggProperties& /*properties*/) const {
        BedrockSnifferEggProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSnifferEggProperties::fromMap(properties));
    }
};
