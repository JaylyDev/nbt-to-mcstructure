#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCopperBulbBlockProperties {
    std::string lit;
    std::string powered;

    static JavaCopperBulbBlockProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "lit", "false"),
            getProp(props, "powered", "false"),
        };
    }
};

using BedrockCopperBulbBlockProperties = WaxedCopperBulbStates;

class CopperBulbBlockTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCopperBulbBlockProperties& properties) const {
        BedrockCopperBulbBlockProperties state;
        state.lit = (properties.lit == "true");
        state.powered_bit = (properties.powered == "true");
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCopperBulbBlockProperties::fromMap(properties));
    }
};
