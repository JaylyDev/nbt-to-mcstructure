#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaCakeProperties {
    std::string bites;

    static JavaCakeProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "bites", "0"),
        };
    }
};

using BedrockCakeProperties = CakeStates;

class CakeTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCakeProperties& properties) const {
        BedrockCakeProperties state;
        state.bite_counter = parseIntRange<0, 6>(properties.bites);
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCakeProperties::fromMap(properties));
    }
};
