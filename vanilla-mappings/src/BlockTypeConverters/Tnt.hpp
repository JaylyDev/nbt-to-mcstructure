#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTntProperties {
    std::string unstable;

    static JavaTntProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .unstable = getProp(props, "unstable"),
        };
    }
};

using BedrockTntProperties = TntStates;

class TntTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTntProperties& /*properties*/) const {
        BedrockTntProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTntProperties::fromMap(properties));
    }
};
