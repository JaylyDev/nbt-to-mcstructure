#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSugarCaneProperties {
    std::string age;

    static JavaSugarCaneProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age"),
        };
    }
};

using BedrockSugarCaneProperties = EmptyStates;

class SugarCaneTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSugarCaneProperties& /*properties*/) const {
        BedrockSugarCaneProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSugarCaneProperties::fromMap(properties));
    }
};
