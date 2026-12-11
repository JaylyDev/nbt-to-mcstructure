#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLeverProperties {
    std::string face;
    std::string facing;
    std::string powered;

    static JavaLeverProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "face"),
            getProp(props, "facing"),
            getProp(props, "powered"),
        };
    }
};

using BedrockLeverProperties = LeverStates;

class LeverTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLeverProperties& /*properties*/) const {
        BedrockLeverProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLeverProperties::fromMap(properties));
    }
};
