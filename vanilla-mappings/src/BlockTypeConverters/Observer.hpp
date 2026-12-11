#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaObserverProperties {
    std::string facing;
    std::string powered;

    static JavaObserverProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "powered"),
        };
    }
};

using BedrockObserverProperties = ObserverStates;

class ObserverTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaObserverProperties& /*properties*/) const {
        BedrockObserverProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaObserverProperties::fromMap(properties));
    }
};
