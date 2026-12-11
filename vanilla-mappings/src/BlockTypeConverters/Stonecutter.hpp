#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaStonecutterProperties {
    std::string facing;

    static JavaStonecutterProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
        };
    }
};

using BedrockStonecutterProperties = EmptyStates;

class StonecutterTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStonecutterProperties& /*properties*/) const {
        BedrockStonecutterProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaStonecutterProperties::fromMap(properties));
    }
};
