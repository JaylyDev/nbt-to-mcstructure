#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaFrostedIceProperties {
    std::string age;

    static JavaFrostedIceProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
        };
    }
};

using BedrockFrostedIceProperties = FrostedIceStates;

class FrostedIceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFrostedIceProperties& properties) const {
        BedrockFrostedIceProperties state{};
        state.age = parseIntRange<0, 15>(properties.age);

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFrostedIceProperties::fromMap(properties));
    }
};
