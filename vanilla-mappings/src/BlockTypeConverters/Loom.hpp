#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLoomProperties {
    std::string facing;

    static JavaLoomProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
        };
    }
};

using BedrockLoomProperties = LoomStates;

class LoomTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLoomProperties& /*properties*/) const {
        BedrockLoomProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLoomProperties::fromMap(properties));
    }
};
