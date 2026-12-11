#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaCarrotProperties {
    std::string age;

    static JavaCarrotProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
        };
    }
};

using BedrockCarrotProperties = CarrotsStates;

class CarrotTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCarrotProperties& properties) const {
        BedrockCarrotProperties state;
        state.growth = parseIntRange<0, 7>(properties.age);
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCarrotProperties::fromMap(properties));
    }
};
