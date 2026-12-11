#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSculkCatalystProperties {
    std::string bloom;

    static JavaSculkCatalystProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "bloom"),
        };
    }
};

using BedrockSculkCatalystProperties = SculkCatalystStates;

class SculkCatalystTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkCatalystProperties& /*properties*/) const {
        BedrockSculkCatalystProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSculkCatalystProperties::fromMap(properties));
    }
};
