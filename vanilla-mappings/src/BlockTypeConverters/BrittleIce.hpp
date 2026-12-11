#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaBrittleIceProperties {
    std::string age;

    static JavaBrittleIceProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age", "0"),
        };
    }
};

using BedrockBrittleIceProperties = BrittleIceStates;

class BrittleIceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBrittleIceProperties& properties) const {
        BedrockBrittleIceProperties state;
        state.age = parseIntRange<0, 15>(properties.age);
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBrittleIceProperties::fromMap(properties));
    }
};
