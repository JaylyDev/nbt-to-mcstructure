#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaVaultProperties {
    std::string facing;
    std::string ominous;
    std::string vault_state;

    static JavaVaultProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .facing = getProp(props, "facing"),
            .ominous = getProp(props, "ominous"),
            .vault_state = getProp(props, "vault_state"),
        };
    }
};

using BedrockVaultProperties = VaultStates;

class VaultTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaVaultProperties& /*properties*/) const {
        BedrockVaultProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaVaultProperties::fromMap(properties));
    }
};
