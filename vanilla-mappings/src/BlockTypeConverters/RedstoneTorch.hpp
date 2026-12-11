#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaRedstoneTorchProperties {
    std::string lit;

    static JavaRedstoneTorchProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "lit"),
        };
    }
};

using BedrockRedstoneTorchProperties = RedstoneTorchStates;

class RedstoneTorchTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRedstoneTorchProperties& /*properties*/) const {
        BedrockRedstoneTorchProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaRedstoneTorchProperties::fromMap(properties));
    }
};
