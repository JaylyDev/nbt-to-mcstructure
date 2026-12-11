#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaFarmProperties {
    std::string moisture;

    static JavaFarmProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "moisture", "0"),
        };
    }
};

using BedrockFarmProperties = FarmlandStates;

class FarmTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFarmProperties& /*properties*/) const {
        BedrockFarmProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFarmProperties::fromMap(properties));
    }
};
