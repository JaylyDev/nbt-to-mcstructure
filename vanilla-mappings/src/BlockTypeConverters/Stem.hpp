#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaStemProperties {
    std::string age;

    static JavaStemProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age"),
        };
    }
};

using BedrockStemProperties = MelonStemStates;

class StemTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStemProperties& /*properties*/) const {
        BedrockStemProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaStemProperties::fromMap(properties));
    }
};
