#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaNetherWartProperties {
    std::string age;

    static JavaNetherWartProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age"),
        };
    }
};

using BedrockNetherWartProperties = NetherWartStates;

class NetherWartTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaNetherWartProperties& /*properties*/) const {
        BedrockNetherWartProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaNetherWartProperties::fromMap(properties));
    }
};
