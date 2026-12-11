#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTurtleEggProperties {
    std::string eggs;
    std::string hatch;

    static JavaTurtleEggProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .eggs = getProp(props, "eggs"),
            .hatch = getProp(props, "hatch"),
        };
    }
};

using BedrockTurtleEggProperties = TurtleEggStates;

class TurtleEggTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTurtleEggProperties& /*properties*/) const {
        BedrockTurtleEggProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTurtleEggProperties::fromMap(properties));
    }
};
