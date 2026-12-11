#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaCactusProperties {
    std::string age;

    static JavaCactusProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
        };
    }
};

using BedrockCactusProperties = CactusStates;

class CactusTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCactusProperties& properties) const {
        BedrockCactusProperties state;
        state.age = parseIntRange<0, 15>(properties.age);
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCactusProperties::fromMap(properties));
    }
};
