#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaPotatoProperties {
    std::string age;

    static JavaPotatoProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age"),
        };
    }
};

using BedrockPotatoProperties = PotatoesStates;

class PotatoTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPotatoProperties& /*properties*/) const {
        BedrockPotatoProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPotatoProperties::fromMap(properties));
    }
};
