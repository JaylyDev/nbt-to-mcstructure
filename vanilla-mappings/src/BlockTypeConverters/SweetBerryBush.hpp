#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSweetBerryBushProperties {
    std::string age;

    static JavaSweetBerryBushProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age"),
        };
    }
};

using BedrockSweetBerryBushProperties = SweetBerryBushStates;

class SweetBerryBushTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSweetBerryBushProperties& /*properties*/) const {
        BedrockSweetBerryBushProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSweetBerryBushProperties::fromMap(properties));
    }
};
